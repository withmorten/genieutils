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

#include "genie/dat/UnitCommand.h"

namespace genie
{

//------------------------------------------------------------------------------
RGE_Task::RGE_Task()
{
}

//------------------------------------------------------------------------------
RGE_Task::~RGE_Task()
{
}

//------------------------------------------------------------------------------
void RGE_Task::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

//------------------------------------------------------------------------------
void RGE_Task::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  serialize<int16_t>(task_type);
  serialize<int16_t>(id);
  serialize<uint8_t>(is_default);
  serialize<int16_t>(action_type);
  serialize<int16_t>(object_group);
  serialize<int16_t>(object_id);
  serialize<int16_t>(terrain_id);
  serialize<int16_t>(attribute_type);
  serialize<int16_t>(attribute_type2);
  serialize<int16_t>(attribute_type3);
  serialize<int16_t>(attribute_type4);
  serialize<float>(work_val1);
  serialize<float>(work_val2);
  serialize<float>(work_range);
  serialize<uint8_t>(search_flag);
  serialize<float>(search_wait_time);
  serialize<uint8_t>(combat_level);
  serialize<uint8_t>(combat_level_flag);
  serialize<int16_t>(work_flag);
  serialize<int16_t>(work_flag2);
  serialize<uint8_t>(owner_type);
  serialize<uint8_t>(holding_attr);
  serialize<uint8_t>(state_building);
  serialize<int16_t>(move_sprite);
  serialize<int16_t>(work_sprite);
  serialize<int16_t>(work_sprite2);
  serialize<int16_t>(carry_sprite);
  serialize<int16_t>(work_sound);
  serialize<int16_t>(work_sound2);
  if (gv >= GV_C4 && gv <= GV_LatestDE2)
  {
    serialize<uint32_t>(WwiseResourceGatheringSoundID);
    serialize<uint32_t>(WwiseResourceDepositSoundID);
    if (gv >= GV_C28)
    {
      serialize<int16_t>(Enabled);
    }
  }
}

}
