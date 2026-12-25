"""Switches genieutils and AGE between Tapsa's names and the original names.

    python rename.py apply    Tapsa's names -> original names
    python rename.py undo     original names -> Tapsa's names

Needs: python -m pip install libclang, Visual Studio, and genieutils, AGE and
vendor next to each other. Both working trees are changed together, or not at
all if anything looks wrong. The names are in names.txt.

Keep the renamed code on its own branch, made from port. To bring changes from
there back to port: commit them, undo, and copy over what differs from port.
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
    if problems:
        print(*sorted(set(problems))[:60], sep='\n')
        sys.exit(f'{len(set(problems))} problems, nothing was changed')

    files = collections.defaultdict(list)
    for (path, offset), (old, new) in edits.items():
        if old != new:
            files[path].append((offset, old.encode(), new.encode()))
    for path, changes in files.items():
        text = open(path, 'rb').read()
        for offset, old, new in sorted(changes, reverse=True):
            assert text[offset:offset + len(old)] == old
            text = text[:offset] + new + text[offset + len(old):]
        with open(path, 'wb') as file:
            file.write(text)
    print(f'{sum(map(len, files.values()))} names changed in {len(files)} files')


if __name__ == '__main__':
    main()
