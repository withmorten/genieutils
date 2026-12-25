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

#include "genie/dat/SoundItem.h"
#include <string.h>

namespace genie
{

RGE_Sound_Info::RGE_Sound_Info()
{
}

RGE_Sound_Info::~RGE_Sound_Info()
{
}

//------------------------------------------------------------------------------
void RGE_Sound_Info::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

unsigned short RGE_Sound_Info::getFileNameSize()
{
  if (getGameVersion() < GV_SWGB)
  {
    return 13;
  }
  return 27;
}

void RGE_Sound_Info::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  if (gv > GV_LatestTap && gv < GV_C2 || gv < GV_Tapsa || gv > GV_LatestDE2)
  {
    serialize(name, getFileNameSize());
  }
  else
  {
    serializeDebugString(name);
  }

  if (gv < GV_TEST)
  {
    serialize<int16_t>(ResourceIdS16);
    resource_id = ResourceIdS16;
  }
  else
  {
    serialize<int32_t>(resource_id);
  }
  serialize<int16_t>(percent);

  if (gv >= GV_AoKE3)
  {
    serialize<int16_t>(player_id);
    serialize<int16_t>(culture);
  }
}

}
