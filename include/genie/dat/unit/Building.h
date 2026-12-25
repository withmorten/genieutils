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

#ifndef GENIE_BUILDING_H
#define GENIE_BUILDING_H

#include "genie/file/ISerializable.h"

namespace genie
{

namespace unit
{

/// A building can hold annexes like the town center.
class BuildingAnnex : public ISerializable
{
public:
  void setGameVersion(GameVersion gv) override
  {
    ISerializable::setGameVersion(gv);
  }

  int16_t linked_id = -1;
  std::pair<float, float> Misplacement = {0.f, 0.f};

private:
  void serializeObject(void) override
  {
    serialize<int16_t>(linked_id);
    serializePair<float>(Misplacement);
  }
};

class TRIBE_Master_Building_Object : public ISerializable
{
public:
  TRIBE_Master_Building_Object();
  virtual ~TRIBE_Master_Building_Object();
  virtual void setGameVersion(GameVersion gv);

  int16_t construction_sprite = -1;
  int16_t snow_sprite = -1; //not in aok/aoe/ror
  int16_t DestructionGraphicID = -1;
  int16_t DestructionRubbleGraphicID = -1;
  int16_t ResearchingGraphic = -1;
  int16_t ResearchCompletedGraphic = -1;
  /// Enabler for annex units.
  uint8_t building_connect_flag = 0;
  int16_t building_facet = 0;
  uint8_t build_and_go_away = 0;

  /// These four (4) variables are used when building is created
  int16_t on_build_make_obj = -1;
  int16_t on_build_make_tile = -1;
  /// ES forgot to remove this when AoE was still in its alpha stages
  int16_t on_build_make_overlay = -1;
  int16_t on_build_make_tech = -1;

  uint8_t can_burn = 0;

  static const unsigned short BUILDING_ANNEXES_SIZE = 4;
  std::vector<unit::BuildingAnnex> Annexes;
  int16_t construction_id = -1;
  int16_t open_close_id = -1;
  int16_t open_close_sound = -1;
  int16_t construction_sound = -1;
  uint32_t WwiseTransformSoundID = 0;
  uint32_t WwiseConstructionSoundID = 0;
  uint8_t garrison_units = 0;
  float garrison_heal_rate = 0;
  float garrison_repair_rate = 0;
  int16_t salvage_id = -1;

  /// Related to annexes in any way?
  /// Widespread usage in the AoK alpha 09.07.0222
  static const unsigned short LOOTABLE_RES_COUNT = 6;
  std::vector<uint8_t> pillage_attr;

protected:
  virtual void serializeObject(void);
};

}

}

#endif // GENIE_BUILDING_H
