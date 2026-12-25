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

#include "genie/dat/Techage.h"

namespace genie
{

//------------------------------------------------------------------------------
RGE_Effect::RGE_Effect()
{
}

//------------------------------------------------------------------------------
RGE_Effect::~RGE_Effect()
{
}

//------------------------------------------------------------------------------
void RGE_Effect::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(effect_list);
}

unsigned short RGE_Effect::getNameSize(void)
{
  return 31;
}

//------------------------------------------------------------------------------
void RGE_Effect::serializeObject(void)
{
  GameVersion gv = getGameVersion();
  if (gv > GV_LatestTap && gv < GV_C2 || gv < GV_Tapsa || gv > GV_LatestDE2)
  {
    serialize(name, getNameSize());
  }
  else
  {
    serializeDebugString(name);
  }

  int16_t command_count;
  serializeSize<int16_t>(command_count, effect_list.size());
  serializeSub<RGE_Effect_Command>(effect_list, command_count);
}

}
