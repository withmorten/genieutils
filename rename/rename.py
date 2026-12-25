"""Switches genieutils and AGE between Tapsa's names and the original names.

    python rename.py apply    Tapsa's names -> original names
    python rename.py undo     original names -> Tapsa's names

Needs: python -m pip install libclang, Visual Studio, and genieutils, AGE and
vendor next to each other. Both working trees are changed together, or not at
all if anything looks wrong. The names are in names.txt, the texts AGE shows in
texts.txt.

Keep the renamed code on its own branch, made from port. Rebuild everything
after switching between the two. To bring changes from there back to port:
commit them, undo, and copy over what differs from port.
"""
import argparse
import collections
import ctypes
import glob
import multiprocessing
import os
import re
import subprocess
import sys
import tempfile

import clang.cindex as ci

HERE = os.path.dirname(os.path.abspath(__file__))
K = ci.CursorKind
EXPRESSIONS = (K.MEMBER_REF_EXPR, K.DECL_REF_EXPR)


def read_table(path, undo):
    """Returns {qualified name: new name} for classes and members."""
    table, seen, cls = {}, set(), None
    for number, line in enumerate(open(path, encoding='utf8'), 1):
        line = line.split('#')[0].split('~')[0].strip()
        if not line:
            continue
        header = re.fullmatch(r'\[([\w:]+)(?:\s*=\s*(\w+))?\]', line)
        entry = re.fullmatch(r'(\w+)\s*=\s*(\w+)', line)
        if header:
            old = header[1]
            scope, _, name = old.rpartition('::')
            new = f'{scope}::{header[2] or name}'
            cls = new if undo else old
            pair = (new, name) if undo else (old, header[2] or name)
        elif entry and cls:
            old, new = entry[2], entry[1]
            if not undo:
                old, new = new, old
            pair = (f'{cls}::{old}', new)
            if (cls, new) in seen:
                sys.exit(f'{path}:{number}: {new} is used twice in {cls}')
            seen.add((cls, new))
        else:
            sys.exit(f'{path}:{number}: cannot read this line')
        if pair[0] in table:
            sys.exit(f'{path}:{number}: {pair[0]} is listed twice')
        table[pair[0]] = pair[1]
    return table


def system_includes():
    """Asks Visual Studio where its headers and those of Windows are."""
    installer = os.path.join(os.environ['ProgramFiles(x86)'], 'Microsoft Visual Studio', 'Installer')
    studio = subprocess.run([os.path.join(installer, 'vswhere.exe'), '-latest', '-property', 'installationPath'],
                            capture_output=True, text=True, check=True).stdout.strip()
    setup = os.path.join(studio, 'VC', 'Auxiliary', 'Build', 'vcvars64.bat')
    output = subprocess.run(f'cmd /s /c ""{setup}" >nul && set INCLUDE"', capture_output=True, text=True,
                            env={**os.environ, 'PATH': os.environ['PATH'] + os.pathsep + installer}).stdout
    found = re.search(r'^INCLUDE=(.+)$', output, re.M)
    if not found:
        sys.exit('Cannot find the headers of Visual Studio')
    return [flag for path in found[1].split(';') if path for flag in ('-isystem', path)]


def qualified(cursor):
    names = []
    while cursor is not None and cursor.kind != K.TRANSLATION_UNIT:
        # Members of an anonymous union belong to the class around it.
        if cursor.spelling and '(' not in cursor.spelling:
            names.append(cursor.spelling)
        cursor = cursor.semantic_parent
    return '::'.join(reversed(names))


def written_at(location):
    """Returns the file and offset of a name that was passed to a macro."""
    file, offset = ci.c_object_p(), ctypes.c_uint()
    lib = ci.conf.lib
    lib.clang_getSpellingLocation.argtypes = [ci.SourceLocation] + [ctypes.c_void_p] * 4
    lib.clang_getSpellingLocation(location, ctypes.byref(file), None, None, ctypes.byref(offset))
    return ci.File(file).name if file else None, offset.value


def in_macro(path, offset, member):
    """Returns the offsets of a member in the definition of the macro used at offset."""
    text = open(path, 'rb').read()
    macro = re.compile(rb'\w+').match(text, offset)
    if not macro:
        return []
    body = re.search(rb'^[ \t]*#[ \t]*define[ \t]+' + macro[0] + rb'\b(?:[^\n]*\\\r?\n)*[^\n]*', text, re.M)
    if not body:
        return []
    pattern = re.compile(rb'(?:\.|->)\s*(' + member.encode() + rb')\b')
    return [m.start(1) for m in pattern.finditer(text, body.start(), body.end())]


def scan(job):
    """Finds every place to rename in one source file, or in all headers of a repo."""
    source, headers, flags, table = job
    wanted = {os.path.normcase(p) for p in headers or [source]}
    # Types.h relies on others to include the standard headers.
    lines = ['#include <map>', '#include <string>'] + [f'#include "{h}"' for h in headers or ()]
    extra = [(source, '\n'.join(lines) + '\n')] if headers else None
    unit = ci.Index.create().parse(source, args=flags, unsaved_files=extra)
    errors = [str(d) for d in unit.diagnostics if d.severity >= ci.Diagnostic.Error]
    old_names = {name.rpartition('::')[2] for name in table}
    places, edits, used, odd = {}, {}, set(), set()

    def words(path):
        """Returns {offset: word} for the words in a file that may need renaming."""
        if path not in places:
            full = os.path.normcase(os.path.abspath(path))
            places[path] = full, {}
            if full in wanted:
                for word in re.finditer(rb'\w+', open(full, 'rb').read()):
                    if (text := word[0].decode('latin1')) in old_names:
                        places[path][1][word.start()] = text
        return places[path]

    def visit(cursor, kind):
        place = cursor.location
        path, found = words(place.file.name) if place.file else (None, ())
        offset = place.offset + (kind == K.DESTRUCTOR)
        if offset not in found:
            if path not in wanted or cursor.spelling not in old_names:
                return
            name, offset = written_at(place)
            found = words(name)[1] if name else ()
            if offset not in found:
                target = cursor.referenced
                name = qualified(target) if target is not None else None
                if name in table and kind in EXPRESSIONS:
                    member = name.rpartition('::')[2]
                    offsets = in_macro(path, place.offset, member)
                    for offset in offsets:
                        edits[path, offset] = (member, table[name])
                    if not offsets:
                        odd.add(f'{path}:{place.line}: cannot find where {name} is written')
                return
            path = words(name)[0]
        if kind.is_declaration():
            target = cursor
        else:
            target = cursor.referenced
        if target is not None and target.kind in (K.CONSTRUCTOR, K.DESTRUCTOR):
            target = target.semantic_parent
        if target is None:
            odd.add(f'{path}:{place.line}: cannot tell what {found[offset]} is')
            return
        name = qualified(target)
        if name in table:
            if name.rpartition('::')[2] == found[offset]:
                edits[path, offset] = (found[offset], table[name])
                if kind.is_declaration():
                    used.add(name)
            elif kind == K.MEMBER_REF_EXPR:
                odd.add(f'{path}:{place.line}: expected {name}, found {found[offset]}')

    def walk(cursor):
        kind = cursor.kind
        if kind in EXPRESSIONS or kind.is_declaration() or kind.is_reference():
            visit(cursor, kind)
        for child in cursor.get_children():
            walk(child)

    for top in unit.cursor.get_children():
        if top.location.file and words(top.location.file.name)[0] in wanted:
            walk(top)
    return source, errors, edits, used, odd


def read_texts(path):
    """Returns [(kind, filter list, file, {(control, old text): new text})]."""
    sections = []
    for number, line in enumerate(open(path, encoding='utf8'), 1):
        line = line.rstrip('\n')
        header = re.fullmatch(r'\[(labels|filters|texts)(?: (\w+))? (\S+)\]', line)
        label = re.fullmatch(r'(\w+(?:\[\w+\])?): (.+?) = (.+)', line)
        text = re.fullmatch(r'"((?:[^"\\]|\\.)*)" = "((?:[^"\\]|\\.)*)"', line)
        plain = re.fullmatch(r'(.+?) = (.+)', line)
        if not line or line[0] == '#':
            continue
        if header:
            sections.append((*header.groups(), {}))
            continue
        kind = sections[-1][0] if sections else None
        found = {'labels': label, 'filters': plain, 'texts': text}.get(kind)
        if not found:
            sys.exit(f'{path}:{number}: cannot read this line')
        control, old, new = found.groups() if kind == 'labels' else (None, *found.groups())
        if (control, old) in sections[-1][3]:
            sys.exit(f'{path}:{number}: listed twice')
        sections[-1][3][control, old] = new
    return sections


def change_labels(text, table, undo, missing):
    """Changes the texts of controls, except for spaces and the * around them."""
    for (control, old), new in table.items():
        if undo:
            old, new = new, old
        pattern = re.compile(re.escape(control) + r'\s*=\s*new\s+\w+\([^;"]*"((?:\\n| )*)' +
                             re.escape(old) + r'(?= ?\*?")')
        text, count = pattern.subn(lambda m: m[0][:len(m[0]) - len(old)] + new, text)
        if count != 1:
            missing.append(f'{control}: "{old}" found {count} times')
    return text


def change_filters(lists, text, name, table, undo, missing):
    """Changes the names of search filters where they are listed and compared."""
    names = {new: old for (_, old), new in table.items()} if undo else \
        {old: new for (_, old), new in table.items()}
    pattern = re.compile(name + r'_filters\.Add\("([^"]*)"\)')
    listed = pattern.findall(lists)
    after = [names.get(n, n) for n in listed]
    missing += [f'{name} filter "{n}" does not exist' for n in names if n not in listed]
    if len(set(after)) != len(set(listed)) or len(names) != len(table):
        missing.append(f'Two {name} filters would get the same name')

    def swap(match):
        start, end = match.start(1) - match.start(), match.end(1) - match.start()
        return match[0][:start] + names.get(match[1], match[1]) + match[0][end:]
    return pattern.sub(swap, lists), re.sub(r'label\.compare\("([^"]*)"\)', swap, text)


def change_texts(text, table, undo, missing):
    """Changes whole strings. If the new one is not unique, a comment keeps the old one."""
    names = {old: new for (_, old), new in table.items()}
    literal = r'"((?:[^"\\\n]|\\.)*)"'
    if not undo:
        existing = collections.Counter(re.findall(literal, text))
        shared = collections.Counter(names.values())
        missing += [f'"{old}" does not exist' for old in names if not existing[old]]

        def swap(match):
            new = names.get(match[1])
            if new is None:
                return match[0]
            unique = not existing[new] and shared[new] == 1
            return f'"{new}"' if unique else f'"{new}" /* {match[1]} */'
        return re.sub(literal, swap, text)

    marked = set()

    def swap_marked(match):
        if names.get(match[2]) != match[1]:
            return match[0]
        marked.add(match[2])
        return f'"\0{match[2]}"'
    text = re.sub(literal + r' /\* (.*?) \*/', swap_marked, text)
    back = {new: old for old, new in names.items() if old not in marked}
    existing = set(re.findall(literal, text))
    missing += [f'"{new}" does not exist' for new in back if new not in existing]
    text = re.sub(literal, lambda m: f'"{back[m[1]]}"' if m[1] in back else m[0], text)
    return text.replace('"\0', '"')


def change_all_texts(read, path, undo):
    """Returns the problems. read gives the text of a file as a list of one string."""
    problems = []
    steps = read_texts(path)
    for kind, name, file, table in reversed(steps) if undo else steps:
        missing, content = [], read(file)
        if kind == 'labels':
            content[0] = change_labels(content[0], table, undo, missing)
        elif kind == 'filters':
            lists = read('AGE_Frame/Lists.cpp')
            lists[0], content[0] = change_filters(lists[0], content[0], name, table, undo, missing)
        else:
            content[0] = change_texts(content[0], table, undo, missing)
        problems += [f'texts.txt: {file}: {m}' for m in missing]
    return problems


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('action', choices=('apply', 'undo'))
    parser.add_argument('--root', default=os.path.join(HERE, '..', '..'),
                        help='folder with genieutils, AGE and vendor')
    parser.add_argument('--vendor', help='vendor folder, if it is elsewhere')
    options = parser.parse_args()

    root = os.path.abspath(options.root)
    vendor = os.path.abspath(options.vendor or os.path.join(root, 'vendor'))
    genie, age = os.path.join(root, 'genieutils'), os.path.join(root, 'AGE')
    table = read_table(os.path.join(HERE, 'names.txt'), options.action == 'undo')

    wx = os.path.join(vendor, 'wxWidgets-3.1.4')
    flags = ['--target=x86_64-pc-windows-msvc', '-std=c++20', '-fms-compatibility-version=19.40',
             '-w', '-Wno-invalid-token-paste', '-ferror-limit=20', '-DWIN32', '-D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH',
             '-D_MT', '-I' + os.path.join(genie, 'include')] + system_includes()
    genie_flags = flags + ['-I' + os.path.join(vendor, d) for d in
                           ('win-iconv', '', 'lz4/lib', 'wxWidgets-3.1.4/src/zlib')]
    age_flags = flags + ['-DUNICODE', '-D_UNICODE', '-I' + age, '-I' + os.path.join(age, 'Precompile')]
    age_flags += ['-I' + os.path.join(vendor, d) for d in ('miniaudio', 'win-iconv')]
    age_flags += ['-I' + os.path.join(wx, d) for d in
                  ('include', 'include/msvc', 'lib/vc_x64_lib/mswu')]

    def files_in(folder, pattern, skip):
        found = glob.glob(os.path.join(folder, pattern), recursive=True)
        return [p for p in sorted(found) if not any(word in p for word in skip)]

    jobs = [(s, None, genie_flags) for s in files_in(genie, 'src/**/*.cpp', [os.sep + 'tools' + os.sep])]
    jobs += [(s, None, age_flags) for s in files_in(age, '*.cpp', ['rmcc.cpp', 'miniaudio.cpp']) +
             files_in(age, 'AGE_Frame/*.cpp', [])]
    if len(jobs) < 20:
        sys.exit(f'Only {len(jobs)} source files found in {root}')
    # Files without any of the names do not need to be parsed.
    listed = re.compile(r'\b(?:%s)\b' % '|'.join({name.rpartition('::')[2] for name in table}))
    jobs = [job for job in jobs if listed.search(open(job[0], encoding='latin1').read())]
    jobs.append((os.path.join(genie, 'all_headers.cpp'), files_in(genie, 'include/**/*.h', []), genie_flags))
    jobs.append((os.path.join(age, 'all_headers.cpp'),
                 files_in(age, '*.h', ['resource.h']) + files_in(age, '*.hpp', []), age_flags))
    # The slowest files first, so that they do not hold up the end.
    jobs.sort(key=lambda job: 0 if job[1] else -os.path.getsize(job[0]))
    jobs = [(*job, table) for job in jobs]

    edits, used, problems = {}, set(), []
    with tempfile.TemporaryDirectory() as temp:
        # Nearly all the time goes into wxWidgets, so it is only parsed once.
        common = os.path.join(age, 'Precompile', 'Common.h')
        precompiled = os.path.join(temp, 'Common.pch')
        unit = ci.Index.create().parse(common, args=age_flags + ['-x', 'c++-header'],
                                       options=ci.TranslationUnit.PARSE_INCOMPLETE)
        if errors := [str(d) for d in unit.diagnostics if d.severity >= ci.Diagnostic.Error]:
            sys.exit('\n'.join(errors[:10]))
        unit.save(precompiled)
        del unit
        age_flags += ['-include-pch', precompiled]

        with multiprocessing.Pool(max(1, min(12, (os.cpu_count() or 2) - 2))) as pool:
            for source, errors, found, names, odd in pool.imap_unordered(scan, jobs, chunksize=1):
                problems += [f'{source}: {e}' for e in errors[:3]] + sorted(odd)
                used |= names
                for place, change in found.items():
                    if edits.setdefault(place, change) != change:
                        problems.append(f'{place}: both {edits[place]} and {change}')
    problems += [f'names.txt: {n} does not exist' for n in table if n not in used]

    files = collections.defaultdict(list)
    for (path, offset), (old, new) in edits.items():
        if old != new:
            files[path].append((offset, old, new))
    texts = {}

    def read(path):
        path = os.path.normcase(os.path.abspath(path))
        if path not in texts:
            # One character per byte, whatever the encoding is.
            texts[path] = [open(path, encoding='latin1', newline='').read()]
        return texts[path]

    for path, changes in files.items():
        text = read(path)
        for offset, old, new in sorted(changes, reverse=True):
            assert text[0][offset:offset + len(old)] == old
            text[0] = text[0][:offset] + new + text[0][offset + len(old):]
    problems += change_all_texts(lambda file: read(os.path.join(age, file)),
                                 os.path.join(HERE, 'texts.txt'), options.action == 'undo')
    if problems:
        print(*sorted(set(problems))[:60], sep='\n')
        sys.exit(f'{len(set(problems))} problems, nothing was changed')

    for path, text in texts.items():
        with open(path, 'w', encoding='latin1', newline='') as file:
            file.write(text[0])
    print(f'{sum(map(len, files.values()))} names changed in {len(texts)} files')


if __name__ == '__main__':
    main()
