/*
    geniedat - A library for reading and writing data files of genie
               engine games.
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

#ifndef GENIE_UNKNOWN_H
#define GENIE_UNKNOWN_H
#include "genie/file/ISerializable.h"

namespace genie
{

// Not read by game
class RGE_Elevation_Data_Entry : public ISerializable
{
public:
  RGE_Elevation_Data_Entry();
  virtual ~RGE_Elevation_Data_Entry();
  virtual void setGameVersion(GameVersion gv);

  int32_t elevation_percent = 0;
  int32_t elevation = -1;
  int32_t clumps = 0;
  int32_t spacing = -1;
  int32_t base_terrain_type = 0;
  int32_t base_elevation_type = 0;

private:
  virtual void serializeObject(void);
};

class RGE_Object_Data_Entry : public ISerializable
{
public:
  RGE_Object_Data_Entry();
  virtual ~RGE_Object_Data_Entry();
  virtual void setGameVersion(GameVersion gv);

  int32_t obj_id = -1;
  int32_t terrain = -1;
  uint8_t group_flag = 0;
  uint8_t scale_flag = 0;
  int16_t Padding1 = 0;
  int32_t object_number_per_group = 1;
  int32_t object_number_varience = 0;
  int32_t number_of_groups = 1;
  int32_t group_area = 1;
  int32_t player_id = 0;
  int32_t land_id = 1;
  int32_t land_inner_radius = 2;
  int32_t land_outer_radius = 6;

private:
  virtual void serializeObject(void);
};

class RGE_Terrain_Data_Entry : public ISerializable
{
public:
  RGE_Terrain_Data_Entry();
  virtual ~RGE_Terrain_Data_Entry();
  virtual void setGameVersion(GameVersion gv);

  int32_t terrain_percent = 0;
  int32_t terrain_type = -1;
  int32_t clumps = 0;
  int32_t spacing = 0;
  int32_t base_terrain_type = -1;
  int32_t clumpiness_factor = 0;

private:
  virtual void serializeObject(void);
};

class RGE_Land_Data_Entry : public ISerializable
{
public:
  RGE_Land_Data_Entry();
  virtual ~RGE_Land_Data_Entry();
  virtual void setGameVersion(GameVersion gv);

  int32_t land_id = 1;
  uint32_t terrain_type = 0;
  int32_t land_avoidance_tiles = 2;
  int32_t base_square_radius = 7;
  uint8_t zone = 0;
  uint8_t placement_type = 1;
  int16_t Padding1 = 0;
  int32_t x = 0;
  int32_t y = 0;
  uint8_t amount_of_land_used_percent = 100;
  uint8_t by_player_flag = 1;
  int16_t Padding2 = 0;
  int32_t radius = 10;
  int32_t fade = 25;
  int32_t clumpiness_factor = 8;

private:
  virtual void serializeObject(void);
};

class RGE_Map_Data_Entry : public ISerializable
{
public:
  RGE_Map_Data_Entry();
  virtual ~RGE_Map_Data_Entry();
  virtual void setGameVersion(GameVersion gv);

  int32_t map_id = -1;

  int32_t map_edge_buffer1 = 0;
  int32_t map_edge_buffer2 = 0;
  int32_t map_edge_buffer3 = 0;
  int32_t map_edge_buffer4 = 0;
  int32_t map_edge_fade = 0;
  int32_t land_placement_edge = 10;
  int32_t base_terrain = -1;
  int32_t grown_land_percent = 80;
  int32_t id = 0;

  // These pointers are overwritten
  int32_t MapLandsPtr = 0;
  int32_t MapTerrainsPtr = 0;
  int32_t MapUnitsPtr = 0;
  int32_t MapElevationsPtr = 0;

  std::vector<RGE_Land_Data_Entry> land;
  std::vector<RGE_Terrain_Data_Entry> terrain;
  std::vector<RGE_Object_Data_Entry> objects;
  std::vector<RGE_Elevation_Data_Entry> elevation;

private:
  bool io_all_ = false;

  virtual void serializeObject(void);
};

class RGE_Map_Data : public ISerializable
{
public:
  RGE_Map_Data();
  virtual ~RGE_Map_Data();
  virtual void setGameVersion(GameVersion gv);

  // Overwritten
  int32_t RandomMapsPtr = 0;

  std::vector<RGE_Map_Data_Entry> maps;

private:
  std::vector<std::vector<int32_t>> OldMaps;

  virtual void serializeObject(void);
};

}

#endif // GENIE_UNKNOWN_H
