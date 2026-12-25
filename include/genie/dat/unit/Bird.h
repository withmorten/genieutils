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

#ifndef GENIE_BIRD_H
#define GENIE_BIRD_H

#include "genie/file/ISerializable.h"
#include "../UnitCommand.h"

namespace genie
{

namespace unit
{

class RGE_Master_Action_Object : public ISerializable
{
public:
  RGE_Master_Action_Object();
  virtual ~RGE_Master_Action_Object();
  virtual void setGameVersion(GameVersion gv);
  unsigned short getDropSiteCount(void);

  int16_t default_task = -1;
  float search_radius = 0;
  float work_rate = 0;
  std::vector<int16_t> drop_site;

  /// If activated unit switches villager types
  uint8_t task_by_group = 0;
  int16_t command_sound = -1;
  int16_t move_sound = -1;
  uint32_t WwiseAttackSoundID = 0;
  uint32_t WwiseMoveSoundID = 0;
  /// Some animals have this.
  uint8_t run_pattern = 0;
  std::vector<RGE_Task> tasks; //only in aoe/ror

protected:
  virtual void serializeObject(void);
};

}

}

#endif // GENIE_BIRD_H
