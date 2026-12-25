/*
    geniedat - A library for reading and writing data files of genie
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

#ifndef GENIE_TERRAINBLOCK_H
#define GENIE_TERRAINBLOCK_H
#include "genie/file/ISerializable.h"
#include "genie/dat/TerrainCommon.h"
#include "genie/dat/Terrain.h"
#include "genie/dat/TerrainBorder.h"

namespace genie
{

class RGE_Tile_Size : public ISerializable
{
public:
  RGE_Tile_Size();
  virtual ~RGE_Tile_Size();
  virtual void setGameVersion(GameVersion gv);

  int16_t width;
  int16_t height;
  int16_t y_delta;

private:
  virtual void serializeObject(void);
};

class RGE_Map : public ISerializable
{
public:
  RGE_Map();
  virtual ~RGE_Map();
  virtual void setGameVersion(GameVersion gv);

  uint32_t VirtualFunctionPtr;
  uint32_t map;
  int32_t map_width;
  int32_t map_height;
  int32_t world_width;
  int32_t world_height;
  int16_t PaddingTS;

  std::vector<RGE_Tile_Size> tilesizes;
  std::vector<RGE_Tile_Set> terrain_types;

  std::vector<int16_t> overlay_types; // These are very similar to borders
  std::vector<RGE_Border_Set> border_types;

  uint32_t map_row_offset;
  float map_min_x;
  float map_min_y;
  float map_max_x;
  float map_max_y;
  float map_max_xplus1;
  float map_max_yplus1;

  int16_t num_terrain;
  int16_t num_overlays;
  int16_t num_borders;
  int16_t max_terrain;
  int16_t tile_width;
  int16_t tile_height;
  int16_t tile_half_height;
  int16_t tile_half_width;
  int16_t elev_height;
  int16_t cur_row;
  int16_t cur_col;
  int16_t block_beg_row;
  int16_t block_end_row;
  int16_t block_beg_col;
  int16_t block_end_col;

  uint32_t search_map;
  uint32_t search_map_rows;
  uint8_t any_frame_change;

  uint8_t map_visible_flag;
  uint8_t fog_flag;

  unsigned short getBytesSize(void);
  std::vector<uint8_t> SomeBytes;
  unsigned short getSomethingSize(void);
  std::vector<uint32_t> SomeInt32;

private:
  virtual void serializeObject(void);
};

}

#endif // GENIE_DATFILE_H
