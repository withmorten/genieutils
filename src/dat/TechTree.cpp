/*
    genie/dat - A library for reading and writing data files of genie
               engine games.
    Copyright (C) 2011 - 2013  Armin Preiml
    Copyright (C) 2011 - 2021  Mikko "Tapsa" P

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

#include "genie/dat/TechTree.h"

namespace genie
{

//------------------------------------------------------------------------------
TRIBE_Tech_Tree::TRIBE_Tech_Tree()
{
}

//------------------------------------------------------------------------------
TRIBE_Tech_Tree::~TRIBE_Tech_Tree()
{
}

//------------------------------------------------------------------------------
void TRIBE_Tech_Tree::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(tech_tree_ages);
  updateGameVersion(tech_tree_buildings);
  updateGameVersion(tech_tree_units);
  updateGameVersion(tech_tree_techs);
}

//------------------------------------------------------------------------------
unsigned short TRIBE_Tech_Tree::getCount() //GameVersion gv) // used before 10.84 (GV_AoKB)
{
  if (false) // 10.38 - <10.84
  {
    return 100;
  }
  else
  {
    return 40;
  }
}

//------------------------------------------------------------------------------
void TRIBE_Tech_Tree::serializeObject(void)
{
  uint8_t age_count;
  uint8_t building_count;
  int16_t research_count;
  int16_t unit_count;

  serializeSize<uint8_t>(age_count, tech_tree_ages.size());

  serializeSize<uint8_t>(building_count, tech_tree_buildings.size());

  if (getGameVersion() >= GV_C32)
  {
    serializeSize<int16_t>(unit_count, tech_tree_units.size());
  }
  else
  {
    uint8_t tbc = 0;
    serializeSize<uint8_t>(tbc, tech_tree_units.size());
    unit_count = tbc;
  }

  if (getGameVersion() == GV_CCV2)
  {
    serializeSize<int16_t>(research_count, tech_tree_techs.size());
  }
  else
  {
    uint8_t tbc = 0;
    serializeSize<uint8_t>(tbc, tech_tree_techs.size());
    research_count = tbc;
  }

  serialize<int32_t>(number_grps); // 9.39

  serializeSub<TRIBE_Ages>(tech_tree_ages, age_count);
  serializeSub<TRIBE_Buildings>(tech_tree_buildings, building_count);
  serializeSub<TRIBE_Units>(tech_tree_units, unit_count);
  serializeSub<TRIBE_Technologies>(tech_tree_techs, research_count);
}

//------------------------------------------------------------------------------
TRIBE_Ages::TRIBE_Ages()
{
}

//------------------------------------------------------------------------------
TRIBE_Ages::~TRIBE_Ages()
{
}

void TRIBE_Ages::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  age_preregs.setGameVersion(gv);
  bld_per_zone.resize(getZoneCount());
  grp_len_per_zone.resize(getZoneCount());
}

//------------------------------------------------------------------------------
unsigned short TRIBE_Ages::getZoneCount()
{
  if (getGameVersion() >= GV_SWGB)
  {
    return 20;
  }
  else if (getGameVersion() >= GV_AoKB) // 10.38
  {
    return 10;
  }
  else
  {
    return 3;
  }
}

//------------------------------------------------------------------------------
void TRIBE_Ages::serializeObject(void)
{
  serialize<int32_t>(age_id);
  serialize<uint8_t>(age_status);

  // All of these need rework. Used + actual? Fix actual!
  uint8_t count;
  if (getGameVersion() < GV_AoKB) // < 10.84
  {
    serialize<uint8_t>(count);
    serialize<int32_t>(dependent_building_ids, TRIBE_Tech_Tree::getCount());

    serialize<uint8_t>(count);
    serialize<int32_t>(dependent_unit_ids, TRIBE_Tech_Tree::getCount());

    serialize<uint8_t>(count);
    serialize<int32_t>(dependent_tech_ids, TRIBE_Tech_Tree::getCount());
  }
  else if (getGameVersion() == GV_CCV2)
  {
    serializeSize<uint8_t>(count, dependent_building_ids.size());
    serialize<int32_t>(dependent_building_ids, count);

    int16_t connected_units_count = 0;
    serializeSize<int16_t>(connected_units_count, dependent_unit_ids.size());
    serialize<int32_t>(dependent_unit_ids, connected_units_count);

    serializeSize<uint8_t>(count, dependent_tech_ids.size());
    serialize<int32_t>(dependent_tech_ids, count);
  }
  else
  {
    serializeSize<uint8_t>(count, dependent_building_ids.size());
    serialize<int32_t>(dependent_building_ids, count);

    serializeSize<uint8_t>(count, dependent_unit_ids.size());
    serialize<int32_t>(dependent_unit_ids, count);

    serializeSize<uint8_t>(count, dependent_tech_ids.size());
    serialize<int32_t>(dependent_tech_ids, count);
  }

  serialize<ISerializable>(age_preregs);

  // 9.39
  {
    serialize<uint8_t>(num_building_levels);
    serialize<uint8_t>(bld_per_zone, getZoneCount());
    serialize<uint8_t>(grp_len_per_zone, getZoneCount());
    serialize<uint8_t>(max_age_len);
    serialize<int32_t>(node_type); // 9.51
  }
}

//------------------------------------------------------------------------------
TRIBE_Buildings::TRIBE_Buildings() : dep_units_tech_per_ages(AGES), num_unit_tech_zones_per_ages(AGES)
{
}

//------------------------------------------------------------------------------
TRIBE_Buildings::~TRIBE_Buildings()
{
}

void TRIBE_Buildings::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
  building_preregs.setGameVersion(gv);
}

//------------------------------------------------------------------------------
void TRIBE_Buildings::serializeObject(void)
{
  serialize<int32_t>(building_id);
  serialize<uint8_t>(building_status);

  uint8_t count;
  if (getGameVersion() < GV_AoKB) // < 10.84
  {
    serialize<uint8_t>(count);
    serialize<int32_t>(dependent_building_ids, TRIBE_Tech_Tree::getCount());

    serialize<uint8_t>(count);
    serialize<int32_t>(dependent_unit_ids, TRIBE_Tech_Tree::getCount());

    serialize<uint8_t>(count);
    serialize<int32_t>(dependent_tech_ids, TRIBE_Tech_Tree::getCount());
  }
  else if (getGameVersion() == GV_CCV2)
  {
    serializeSize<uint8_t>(count, dependent_building_ids.size());
    serialize<int32_t>(dependent_building_ids, count);

    int16_t connected_units_count = 0;
    serializeSize<int16_t>(connected_units_count, dependent_unit_ids.size());
    serialize<int32_t>(dependent_unit_ids, connected_units_count);

    serializeSize<uint8_t>(count, dependent_tech_ids.size());
    serialize<int32_t>(dependent_tech_ids, count);
  }
  else
  {
    serializeSize<uint8_t>(count, dependent_building_ids.size());
    serialize<int32_t>(dependent_building_ids, count);

    serializeSize<uint8_t>(count, dependent_unit_ids.size());
    serialize<int32_t>(dependent_unit_ids, count);

    serializeSize<uint8_t>(count, dependent_tech_ids.size());
    serialize<int32_t>(dependent_tech_ids, count);
  }

  serialize<ISerializable>(building_preregs);

  // 9.39
  {
    serialize<uint8_t>(level_no);
    serialize<uint8_t>(dep_units_tech_per_ages, AGES);
    serialize<uint8_t>(num_unit_tech_zones_per_ages, AGES); // 9.42
    serialize<int32_t>(node_type);              // 9.51
    serialize<int32_t>(inabling_tech_id);      // 9.91
  }
}

//------------------------------------------------------------------------------
TRIBE_Units::TRIBE_Units()
{
}

//------------------------------------------------------------------------------
TRIBE_Units::~TRIBE_Units()
{
}

void TRIBE_Units::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
  unit_preregs.setGameVersion(gv);
}

//------------------------------------------------------------------------------
void TRIBE_Units::serializeObject(void)
{
  serialize<int32_t>(unit_id);
  serialize<uint8_t>(unit_status);
  serialize<int32_t>(build_from);

  serialize<ISerializable>(unit_preregs);

  // 9.39
  {
    serialize<int32_t>(grp_id);

    uint8_t count;
    if (getGameVersion() < GV_AoKB) // < 10.84
    {
      serialize<uint8_t>(count);
      serialize<int32_t>(dependent_unit_ids, TRIBE_Tech_Tree::getCount());
    }
    else
    {
      serializeSize<uint8_t>(count, dependent_unit_ids.size());
      serialize<int32_t>(dependent_unit_ids, count);
    }

    serialize<int32_t>(level_no);    // 9.46
    serialize<int32_t>(trigger_tech_id); // 9.5
    serialize<int32_t>(node_type);         // 9.51
    serialize<int32_t>(inabling_tech_id); // 9.91
  }
}

//------------------------------------------------------------------------------
TRIBE_Technologies::TRIBE_Technologies()
{
}

//------------------------------------------------------------------------------
TRIBE_Technologies::~TRIBE_Technologies()
{
}

void TRIBE_Technologies::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
  tech_preregs.setGameVersion(gv);
}

//------------------------------------------------------------------------------
void TRIBE_Technologies::serializeObject(void)
{
  serialize<int32_t>(tech_id);
  serialize<uint8_t>(tech_status);
  serialize<int32_t>(research_from);

  uint8_t count;
  if (getGameVersion() < GV_AoKB) // < 10.84
  {
    serialize<uint8_t>(count);
    serialize<int32_t>(dependent_building_ids, TRIBE_Tech_Tree::getCount());

    serialize<uint8_t>(count);
    serialize<int32_t>(dependent_units_ids, TRIBE_Tech_Tree::getCount());

    serialize<uint8_t>(count);
    serialize<int32_t>(dependent_tech_ids, TRIBE_Tech_Tree::getCount());
  }
  else
  {
    serializeSize<uint8_t>(count, dependent_building_ids.size());
    serialize<int32_t>(dependent_building_ids, count);

    serializeSize<uint8_t>(count, dependent_units_ids.size());
    serialize<int32_t>(dependent_units_ids, count);

    serializeSize<uint8_t>(count, dependent_tech_ids.size());
    serialize<int32_t>(dependent_tech_ids, count);
  }

  serialize<ISerializable>(tech_preregs);

  // 9.39
  {
    serialize<int32_t>(grp_id);
    serialize<int32_t>(level_no); // 9.46
    serialize<int32_t>(node_type);      // 9.51
  }
}

}
