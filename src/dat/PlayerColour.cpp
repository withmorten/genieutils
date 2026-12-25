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

#include "genie/dat/PlayerColour.h"
#include <string.h>

namespace genie
{

RGE_Color_Table::RGE_Color_Table()
{
}

RGE_Color_Table::~RGE_Color_Table()
{
}

//------------------------------------------------------------------------------
void RGE_Color_Table::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

void RGE_Color_Table::serializeObject(void)
{
  if (getGameVersion() < GV_AoKE3)
  {
    serialize(color_table_name, NAME_SIZE);
    serialize<int16_t>(IdS16);
    serialize<int16_t>(resource_id);
    serialize<uint8_t>(MinimapColorU8);
    serialize<uint8_t>(type);

    id = IdS16;
    MiniMapColor1 = MinimapColorU8;
  }
  else
  {
    serialize<int32_t>(id);
    serialize<int32_t>(ColorTransformBase);
    serialize<int32_t>(UnitOutlineColor);
    serialize<int32_t>(SelectionColor1);
    serialize<int32_t>(SelectionColor2);
    serialize<int32_t>(MiniMapColor1);
    serialize<int32_t>(MiniMapColor2);
    serialize<int32_t>(MiniMapColor3);
    serialize<int32_t>(reference_id);
  }
}

}
