/*
    genie/dat - A library for reading and writing data files of genie
               engine games.
    Copyright (C) 2014 - 2021  Mikko "Tapsa" P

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

#include "genie/dat/TerrainBlock.h"

namespace genie
{

//------------------------------------------------------------------------------
RGE_Map::RGE_Map()
{
}

//------------------------------------------------------------------------------
RGE_Map::~RGE_Map()
{
}

//------------------------------------------------------------------------------
void RGE_Map::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  terrain_types.resize(RGE_Tile_Set::getTerrainCount(gv));
  updateGameVersion(terrain_types);
  updateGameVersion(border_types);

  tilesizes.resize(SharedTerrain::TILE_TYPE_COUNT);
  SomeBytes.resize(getBytesSize());
  SomeInt32.resize(getSomethingSize());
}

//------------------------------------------------------------------------------
unsigned short RGE_Map::getBytesSize(void)
{
  GameVersion gv = getGameVersion();
  if (gv >= GV_SWGB)
  {
    return 25;
  }

  if (gv >= GV_AoKA)
  {
    return 21;
  }

  if (gv >= GV_AoKE3)
  {
    return 17;
  }

  if (gv >= GV_AoEB)
  {
    return 2; // Padding
  }
  return 0;
}

//------------------------------------------------------------------------------
unsigned short RGE_Map::getSomethingSize(void)
{
  GameVersion gv = getGameVersion();
  if (gv >= GV_AoK)
  {
    return 157;
  }

  if (gv >= GV_AoKB)
  {
    return 84;
  }

  if (gv >= GV_AoKE3)
  {
    return 6;
  }

  if (gv >= GV_AoEB)
  {
    return 5; // 5 pointers
  }
  return 65;
}

//------------------------------------------------------------------------------
/// Size in bytes
/// AoE Trial Beta  36264
/// AoE & RoR       36304
/// AoK A & B       36340
/// AoK             37208
/// TC              42208
/// SWGB & CC       49640
void RGE_Map::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  serialize<uint32_t>(VirtualFunctionPtr); // __vfptr
  serialize<uint32_t>(map);
  serialize<int32_t>(map_width);
  serialize<int32_t>(map_height);
  serialize<int32_t>(world_width);
  serialize<int32_t>(world_height);

  serializeSub<RGE_Tile_Size>(tilesizes, SharedTerrain::TILE_TYPE_COUNT);
  if (gv >= GV_AoE)
  {
    serialize<int16_t>(PaddingTS); // Padding for TileSizes (32-bit aligned)
  }

  if (isOperation(OP_READ))
  {
    serializeSub<RGE_Tile_Set>(terrain_types, RGE_Tile_Set::getTerrainCount(gv));
  }
  else
  {
    serializeSub<RGE_Tile_Set>(terrain_types, terrain_types.size());
  }

  std::cout << "Terrains: " << terrain_types.size() << std::endl;

  if (gv < GV_AoEB)
  {
    serialize<int16_t>(overlay_types, (16 * 1888) / 2);
  }
  if (gv < GV_C9 || gv > GV_LatestDE2)
  {
    // TerrainBorders seem to be unused (are empty) in GV > AoK Alpha
    if (gv != GV_CCV && gv != GV_CCV2 && gv != GV_TCV)
    {
      serializeSub<RGE_Border_Set>(border_types, 16);
    }

    // Probably filled after loading map in game.
    serialize<uint32_t>(map_row_offset);
  }

  if (gv >= GV_AoKA)
  {
    serialize<float>(map_min_x);
    serialize<float>(map_min_y);
    serialize<float>(map_max_x);
    serialize<float>(map_max_y);
    if (gv >= GV_AoK)
    {
      serialize<float>(map_max_xplus1);
      serialize<float>(map_max_yplus1);
    }
  }

  serialize<int16_t>(num_terrain);
  if (gv < GV_AoEB)
  {
    serialize<int16_t>(num_overlays);
  }
  serialize<int16_t>(num_borders);
  serialize<int16_t>(max_terrain);
  serialize<int16_t>(tile_width);
  serialize<int16_t>(tile_height);
  serialize<int16_t>(tile_half_height);
  serialize<int16_t>(tile_half_width);
  serialize<int16_t>(elev_height);
  serialize<int16_t>(cur_row);
  serialize<int16_t>(cur_col);
  serialize<int16_t>(block_beg_row);
  serialize<int16_t>(block_end_row);
  serialize<int16_t>(block_beg_col);
  serialize<int16_t>(block_end_col);

  if (gv >= GV_AoKE3)
  {
    serialize<uint32_t>(search_map);
    serialize<uint32_t>(search_map_rows);
    serialize<uint8_t>(any_frame_change);
  }
  else
  {
    // Padding fix
    uint32_t any = any_frame_change;
    serialize<uint32_t>(any);
    any_frame_change = any;

    serialize<uint32_t>(search_map);
    serialize<uint32_t>(search_map_rows);
  }
  serialize<uint8_t>(map_visible_flag);
  serialize<uint8_t>(fog_flag); // Always 1

  //From here on data is filled in game anyway.
  if (gv < GV_C9 || gv > GV_LatestDE2)
  {
    //There are two 32-bit pointers random map and game world, rest should be all 0.
    serialize<uint8_t>(SomeBytes, getBytesSize());

    // Few pointers and small numbers.
    serialize<uint32_t>(SomeInt32, getSomethingSize());
  }
}

//------------------------------------------------------------------------------
RGE_Tile_Size::RGE_Tile_Size()
{
}

//------------------------------------------------------------------------------
RGE_Tile_Size::~RGE_Tile_Size()
{
}

//------------------------------------------------------------------------------
void RGE_Tile_Size::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

//------------------------------------------------------------------------------
void RGE_Tile_Size::serializeObject(void)
{
  serialize<int16_t>(width);
  serialize<int16_t>(height);
  if (getGameVersion() >= GV_AoE)
  {
    serialize<int16_t>(y_delta);
  }
}

}
