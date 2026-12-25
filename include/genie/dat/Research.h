/*
    geniedat - A library for reading and writing data files of genie
               engine games.
    Copyright (C) 2011 - 2013  Armin Preiml
    Copyright (C) 2011 - 2022  Mikko "Tapsa" P

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU Lesser General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Lesser General Public License for more details.

    You should have received a copy of the GNU Lesser General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef GENIE_RESEARCH_H
#define GENIE_RESEARCH_H
#include "genie/file/ISerializable.h"
#include "genie/dat/ResearchLocation.h"
#include "ResourceUsage.h"

namespace genie
{

//TODO description. Just adding to vector in file works?
class Tech_Tree : public ISerializable
{
public:
  Tech_Tree();
  virtual ~Tech_Tree();
  virtual void setGameVersion(GameVersion gv);

  /// Size of RequiredTechs vector (4 in aoe/ror and 6 in games >= aok)
  unsigned short getRequiredTechsSize(void);

  /// IDs of researches that are required for this tech to appear.
  /// The size of the array is 4 in aoe/ror and 6 at games >= aok
  std::vector<int16_t> pre_reqs;

  typedef Attribute_Cost<int16_t, int16_t, uint8_t> ResearchResourceCost;

  /// Resource cost in a list of max 3
  std::vector<ResearchResourceCost> attribute_cost;

  /// Holds the number of how much of the required technologies you need.
  int16_t pre_reqs_required = 0;

  /// ID of the civilization that gets this technologie. -1 if unused
  /// MinGameVersion: aok
  int16_t pre_req_civ = -1;

  /// Set to 1 if this tech is enabled in full tech mode or 0 if not.
  /// MinGameVersion: aok
  int16_t pre_req_civ_ignore_full_tech_flag = 0;

  union
  {
    /// Index of the name in language.dll
    int32_t string_id = 7000;
    int16_t LanguageDLLNameU16;
  };
  union
  {
    /// Index of the description in language.dll
    int32_t string_id2 = 8000;
    int16_t LanguageDLLDescriptionU16;
  };

  /// Holds the techage id that corresponds to this data
  int16_t effect = -1;

  /// Age tech or not: 0 for regular and 2 for age.
  int16_t track = 0;

  /// ID of the research's icon in icon.slp (frame number - 1)
  int16_t icon = -1;

  /// The first number is 100 000 plus the Language FIle ID for the name/description.
  int32_t help_string_id = 107000;
  /// The second number is 150 000 plus the Language File ID for TheSecondName.
  int32_t help_page_id = 150000;

  /// Internal name
  std::string name = "";

  /// Second internal name
  /// MinGameVersion: SWGB
  std::string Name2 = "";

  uint8_t Repeatable = false;

  std::vector<ResearchLocation> ResearchLocations = std::vector<ResearchLocation>(1);

private:
  virtual void serializeObject(void);
};

}

#endif // GENIE_RESEARCH_H
