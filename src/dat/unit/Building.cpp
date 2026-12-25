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

#include "genie/dat/unit/Building.h"

namespace genie
{

namespace unit
{

TRIBE_Master_Building_Object::TRIBE_Master_Building_Object() : //Creatable(),
  Annexes(BUILDING_ANNEXES_SIZE), pillage_attr(LOOTABLE_RES_COUNT)
{
}

TRIBE_Master_Building_Object::~TRIBE_Master_Building_Object()
{
}

//------------------------------------------------------------------------------
void TRIBE_Master_Building_Object::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

void TRIBE_Master_Building_Object::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  serialize<int16_t>(construction_sprite);

  if (gv >= GV_TC) // 11.53
  {
    serialize<int16_t>(snow_sprite);

    if (gv <= GV_LatestDE2 && gv >= GV_C10)
    {
      serialize<int16_t>(DestructionGraphicID);

      if (gv >= GV_C12)
      {
        serialize<int16_t>(DestructionRubbleGraphicID);

        if (gv >= GV_C13)
        {
          serialize<int16_t>(ResearchingGraphic);
          serialize<int16_t>(ResearchCompletedGraphic);
        }
      }
    }
  }

  serialize<uint8_t>(building_connect_flag);
  serialize<int16_t>(building_facet);
  serialize<uint8_t>(build_and_go_away);
  serialize<int16_t>(on_build_make_obj);
  serialize<int16_t>(on_build_make_tile);
  serialize<int16_t>(on_build_make_overlay); // No longer used
  serialize<int16_t>(on_build_make_tech);

  if (gv >= GV_AoKE3)
  {
    serialize<uint8_t>(can_burn);
    serializeSub<unit::BuildingAnnex>(Annexes, BUILDING_ANNEXES_SIZE); // 40 bytes
    if (gv >= GV_AoKA)
    {
      serialize<int16_t>(construction_id); // 9.89
    }
    serialize<int16_t>(open_close_id);
    serialize<int16_t>(open_close_sound);
  }

  serialize<int16_t>(construction_sound);

  if (gv >= GV_AoKE3)
  {
    if (gv >= GV_C4 && gv <= GV_LatestDE2)
    {
      serialize<uint32_t>(WwiseTransformSoundID);
      serialize<uint32_t>(WwiseConstructionSoundID);
    }
    serialize<uint8_t>(garrison_units);
    serialize<float>(garrison_heal_rate);
    serialize<float>(garrison_repair_rate);
    {
      serialize<int16_t>(salvage_id); // 9.06
      // 9.06 - 9.25 -> 5 x 2 x int16_t
      serialize<uint8_t>(pillage_attr, LOOTABLE_RES_COUNT); // 9.26
    }
  }
}

}

}
