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

#ifndef GENIE_UNITCOMMAND_H
#define GENIE_UNITCOMMAND_H
#include "genie/file/ISerializable.h"

namespace genie
{

class RGE_Task : public ISerializable
{
public:
  RGE_Task();
  virtual ~RGE_Task();
  virtual void setGameVersion(GameVersion gv);

  int16_t task_type = 1;
  int16_t id = -1;
  uint8_t is_default = false;
  int16_t action_type = 0;
  int16_t object_group = -1;
  int16_t object_id = -1;
  int16_t terrain_id = -1;
  int16_t attribute_type = -1;
  int16_t attribute_type2 = -1;
  int16_t attribute_type3 = -1;
  int16_t attribute_type4 = -1;
  float work_val1 = 0;
  float work_val2 = 0;
  float work_range = 0;
  uint8_t search_flag = 0;
  float search_wait_time = 0;
  uint8_t combat_level = 0;
  uint8_t combat_level_flag = false;
  int16_t work_flag = 0;
  int16_t work_flag2 = 0;
  uint8_t owner_type = 0;
  uint8_t holding_attr = false;
  uint8_t state_building = false;
  int16_t move_sprite = -1;
  int16_t work_sprite = -1;
  int16_t work_sprite2 = -1;
  int16_t carry_sprite = -1;
  int16_t work_sound = -1;
  int16_t work_sound2 = -1;
  uint32_t WwiseResourceGatheringSoundID = 0;
  uint32_t WwiseResourceDepositSoundID = 0;
  int16_t Enabled = -1;

private:
  virtual void serializeObject(void);
};

}

#endif // GENIE_UNITCOMMAND_H
