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

#include "genie/dat/TerrainBorder.h"

namespace genie
{

//------------------------------------------------------------------------------
RGE_Border_Set::RGE_Border_Set() : borders(TILE_TYPE_COUNT)
{
}

//------------------------------------------------------------------------------
RGE_Border_Set::~RGE_Border_Set()
{
}

//------------------------------------------------------------------------------
void RGE_Border_Set::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

//------------------------------------------------------------------------------
unsigned short RGE_Border_Set::getNameSize()
{
  return 13;
}

//------------------------------------------------------------------------------
void RGE_Border_Set::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  serialize<uint8_t>(loaded);
  serialize<uint8_t>(random);

  serialize(name, getNameSize());
  serialize(pict_name, getNameSize());

  if (gv >= GV_AoEB)
  {
    serialize<int32_t>(resource_id);
  }
  serialize<int32_t>(shape);
  serialize<int32_t>(sound);
  serialize<uint8_t>(map_color, 3);

  serialize<uint8_t>(is_animated);
  serialize<int16_t>(animation_frames);
  serialize<int16_t>(pause_frames);
  serialize<float>(interval);
  serialize<float>(pause_between_loops);
  serialize<int16_t>(frame);
  serialize<int16_t>(draw_frame);
  serialize<float>(animate_last);
  serialize<uint8_t>(frame_changed);
  serialize<uint8_t>(drawn);

  for (auto &sub : borders)
  {
    serializeSub<RGE_TOB_Picts>(sub, gv == GV_MIK ? 13 : 12);
  }

  serialize<int16_t>(draw_tile);
  serialize<int16_t>(underlay_terrain);

  if (gv != GV_MIK)
  {
    serialize<int16_t>(border_style);
  }
}

}
