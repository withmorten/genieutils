/*
    geniedat - A library for reading and writing data files of genie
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

#ifndef GENIE_TECHTREE_H
#define GENIE_TECHTREE_H
#include "genie/file/ISerializable.h"

namespace genie
{

class TRIBE_Ages;
class TRIBE_Buildings;
class TRIBE_Units;
class TRIBE_Technologies;

class TRIBE_Tech_Tree : public ISerializable
{
public:
  TRIBE_Tech_Tree();
  virtual ~TRIBE_Tech_Tree();
  virtual void setGameVersion(GameVersion gv);

  /// Number of total unit/tech groups
  int32_t number_grps = 1; //1

  std::vector<TRIBE_Ages> tech_tree_ages;

  std::vector<TRIBE_Buildings> tech_tree_buildings;

  std::vector<TRIBE_Units> tech_tree_units;

  std::vector<TRIBE_Technologies> tech_tree_techs;

  static unsigned short getCount(); //GameVersion gv);

private:
  virtual void serializeObject(void);
};

namespace techtree
{

class TRIBE_Preregs : public ISerializable
{
public:
  void setGameVersion(GameVersion gv) override
  {
    ISerializable::setGameVersion(gv);
    id.resize(getSlots());
    type.resize(getSlots());
  }

  int32_t number_preregs = 0;

  /// Connection lines when selected
  std::vector<int32_t> id;

  /// 0 Age/Tech-level, 1 Building, 2 Unit, 3 Tech.
  std::vector<int32_t> type;

  unsigned short getSlots()
  {
    if (getGameVersion() >= genie::GV_SWGB)
    {
      return 20;
    }
    else if (getGameVersion() >= genie::GV_AoKB)
    {
      return 10;
    }
    else
    {
      return 5;
    }
  }

private:
  void serializeObject(void) override // 84 bytes, 164 in SWGB
  {
    serialize<int32_t>(number_preregs);
    serialize<int32_t>(id, getSlots());
    serialize<int32_t>(type, getSlots());
  }
};

}

/// Contains all items of an age in techtree
class TRIBE_Ages : public ISerializable
{
public:
  TRIBE_Ages();
  virtual ~TRIBE_Ages();
  virtual void setGameVersion(GameVersion gv);

  int32_t age_id = -1;    //Age ID
  uint8_t age_status = 2; //Always 2

  std::vector<int32_t> dependent_building_ids;
  std::vector<int32_t> dependent_unit_ids;
  std::vector<int32_t> dependent_tech_ids;

  techtree::TRIBE_Preregs age_preregs;
  uint8_t num_building_levels = 0;
  std::vector<uint8_t> bld_per_zone;
  std::vector<uint8_t> grp_len_per_zone;
  uint8_t max_age_len = 0;
  int32_t node_type = 0;

  unsigned short getZoneCount();

private:
  virtual void serializeObject(void);
};

class TRIBE_Buildings : public ISerializable
{
public:
  TRIBE_Buildings();
  virtual ~TRIBE_Buildings();
  virtual void setGameVersion(GameVersion gv);

  int32_t building_id = -1;
  uint8_t building_status = 2; //always 2

  std::vector<int32_t> dependent_building_ids;
  std::vector<int32_t> dependent_unit_ids;
  std::vector<int32_t> dependent_tech_ids;

  techtree::TRIBE_Preregs building_preregs;

  static const unsigned short AGES = 5;
  uint8_t level_no = 0;
  std::vector<uint8_t> dep_units_tech_per_ages;
  std::vector<uint8_t> num_unit_tech_zones_per_ages;

  /// 5 One or more connections, 6 No connections.
  int32_t node_type = 0;
  /// Makes available. Used by buildings, which need a research to be available.
  int32_t inabling_tech_id = 0;

private:
  virtual void serializeObject(void);
};

class TRIBE_Units : public ISerializable
{
public:
  TRIBE_Units();
  virtual ~TRIBE_Units();
  virtual void setGameVersion(GameVersion gv);

  int32_t unit_id = -1;
  uint8_t unit_status = 2; //always 2
  int32_t build_from = -1;

  techtree::TRIBE_Preregs unit_preregs;

  int32_t grp_id = -1;

  std::vector<int32_t> dependent_unit_ids;

  /// 1 First, 2 Second.
  int32_t level_no = 0;
  /// Upgrades unit. Used by units, which aren't first in upgrade line.
  int32_t trigger_tech_id = -1;
  /// 2 First in vertical line. 3 Not first.
  int32_t node_type = 0;
  /// Makes available. Used by units, which need a research to be available.
  int32_t inabling_tech_id = -1;

private:
  virtual void serializeObject(void);
};

class TRIBE_Technologies : public ISerializable
{
public:
  TRIBE_Technologies();
  virtual ~TRIBE_Technologies();
  virtual void setGameVersion(GameVersion gv);

  int32_t tech_id = -1;
  uint8_t tech_status = 2; //always 2
  int32_t research_from = -1;

  std::vector<int32_t> dependent_building_ids;
  std::vector<int32_t> dependent_units_ids;
  std::vector<int32_t> dependent_tech_ids;

  techtree::TRIBE_Preregs tech_preregs;

  int32_t grp_id = 0;
  /// 0 Hidden, 1 First, 2 Second.
  int32_t level_no = 0;
  /// 0 First Age. Others.
  int32_t node_type = 0;

private:
  virtual void serializeObject(void);
};

}

#endif // GENIE_TECHTREE_H
