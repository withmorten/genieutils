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

#include "genie/dat/Sound.h"

namespace genie
{

RGE_Sound::RGE_Sound()
{
}

RGE_Sound::~RGE_Sound()
{
}

//------------------------------------------------------------------------------
void RGE_Sound::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(sounds);
}

void RGE_Sound::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  serialize<int16_t>(id);
  serialize<int16_t>(play_at_update_count);

  int16_t file_count;
  serializeSize<int16_t>(file_count, sounds.size());

  if (gv >= GV_TEST)
  {
    serialize<int32_t>(cache_time);
    if (gv >= GV_T8 && gv <= GV_LatestTap || gv >= GV_C11 && gv <= GV_LatestDE2)
    {
      serialize<int16_t>(TotalProbability);
    }
  }

  serializeSub<RGE_Sound_Info>(sounds, file_count);
}

}
