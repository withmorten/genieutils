/*
    genie/dat - A library for reading and writing data files of genie
               engine games.
    Copyright (C) 2011 - 2013  Armin Preiml
    Copyright (C) 2011 - 2024  Mikko "Tapsa" P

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

#include "genie/dat/unit/Bird.h"

namespace genie
{

namespace unit
{

RGE_Master_Action_Object::RGE_Master_Action_Object() //: DeadFish()
{
}

RGE_Master_Action_Object::~RGE_Master_Action_Object()
{
}

//------------------------------------------------------------------------------
void RGE_Master_Action_Object::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  drop_site.resize(getDropSiteCount(), -1);

  updateGameVersion(tasks);
}

unsigned short RGE_Master_Action_Object::getDropSiteCount(void)
{
  GameVersion gv = getGameVersion();
  if (gv <= GV_LatestDE2)
  {
    if (gv >= GV_C21)
    {
      return static_cast<uint16_t>(drop_site.size());
    }

    if (gv >= GV_C15)
    {
      return 3;
    }
  }

  if (gv >= GV_TEST)
  {
    return 2;
  }
  return 1;
}

void RGE_Master_Action_Object::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  serialize<int16_t>(default_task);
  serialize<float>(search_radius);
  serialize<float>(work_rate);

  if (gv >= GV_C21 && gv <= GV_LatestDE2)
  {
    int16_t drop_site_count;
    serializeSize<int16_t>(drop_site_count, drop_site.size());
    serialize<int16_t>(drop_site, drop_site_count);
  }
  else
  {
    serialize<int16_t>(drop_site, getDropSiteCount());
  }
  serialize<uint8_t>(task_by_group);
  serialize<int16_t>(command_sound);
  if (gv >= GV_AoEB)
  {
    serialize<int16_t>(move_sound); // 6.92
  }

  if (gv >= GV_C4 && gv <= GV_LatestDE2)
  {
    serialize<uint32_t>(WwiseAttackSoundID);
    serialize<uint32_t>(WwiseMoveSoundID);
  }
  serialize<uint8_t>(run_pattern);

  if (gv < GV_AoK // 11.24
    || gv >= GV_C15 && gv <= GV_LatestDE2)
  {
    int16_t task_count;
    serializeSize<int16_t>(task_count, tasks.size());
    serializeSub<RGE_Task>(tasks, task_count);
  }
}

}

}
