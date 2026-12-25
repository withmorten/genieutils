/*
    genie/dat - A library for reading and writing data files of genie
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

#include "genie/dat/RandomMap.h"

namespace genie
{

//------------------------------------------------------------------------------
RGE_Map_Data::RGE_Map_Data()
{
}

//------------------------------------------------------------------------------
RGE_Map_Data::~RGE_Map_Data()
{
}

//------------------------------------------------------------------------------
void RGE_Map_Data::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(maps);
}

//------------------------------------------------------------------------------
void RGE_Map_Data::serializeObject()
{
  uint32_t random_map_count;
  if (getGameVersion() < GV_AoEB)
  {
    serializeSize<uint32_t>(random_map_count, OldMaps.size());

    if (isOperation(OP_READ))
    {
      OldMaps.resize(random_map_count);
    }

    for (auto &sub : OldMaps)
    {
      serialize<int32_t>(sub, 852);
    }
  }
  else
  {
    serializeSize<uint32_t>(random_map_count, maps.size());

    serialize<int32_t>(RandomMapsPtr);

    serializeSub<RGE_Map_Data_Entry>(maps, random_map_count);
    serializeSub<RGE_Map_Data_Entry>(maps, random_map_count);
  }
}

//------------------------------------------------------------------------------
RGE_Map_Data_Entry::RGE_Map_Data_Entry()
{
}

//------------------------------------------------------------------------------
RGE_Map_Data_Entry::~RGE_Map_Data_Entry()
{
}

//------------------------------------------------------------------------------
void RGE_Map_Data_Entry::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(land);
  updateGameVersion(terrain);
  updateGameVersion(objects);
  updateGameVersion(elevation);
}

//------------------------------------------------------------------------------
void RGE_Map_Data_Entry::serializeObject(void)
{
  if (!io_all_)
  {
    serialize<int32_t>(map_id);
  }

  // Yes. These are read and written twice.

  serialize<int32_t>(map_edge_buffer1);
  serialize<int32_t>(map_edge_buffer2);
  serialize<int32_t>(map_edge_buffer3);
  serialize<int32_t>(map_edge_buffer4);
  serialize<int32_t>(map_edge_fade);
  serialize<int32_t>(land_placement_edge);
  serialize<int32_t>(base_terrain);
  serialize<int32_t>(grown_land_percent);
  serialize<int32_t>(id);

  uint32_t count;
  serializeSize<uint32_t>(count, land.size());
  serialize<int32_t>(MapLandsPtr);

  if (io_all_)
  {
    serializeSub<RGE_Land_Data_Entry>(land, count);
  }

  serializeSize<uint32_t>(count, terrain.size());
  serialize<int32_t>(MapTerrainsPtr);

  if (io_all_)
  {
    serializeSub<RGE_Terrain_Data_Entry>(terrain, count);
  }

  serializeSize<uint32_t>(count, objects.size());
  serialize<int32_t>(MapUnitsPtr);

  if (io_all_)
  {
    serializeSub<RGE_Object_Data_Entry>(objects, count);
  }

  serializeSize<uint32_t>(count, elevation.size());
  serialize<int32_t>(MapElevationsPtr);

  if (io_all_)
  {
    serializeSub<RGE_Elevation_Data_Entry>(elevation, count);
  }

  io_all_ = !io_all_;
}

//------------------------------------------------------------------------------
RGE_Land_Data_Entry::RGE_Land_Data_Entry()
{
}

//------------------------------------------------------------------------------
RGE_Land_Data_Entry::~RGE_Land_Data_Entry()
{
}

//------------------------------------------------------------------------------
void RGE_Land_Data_Entry::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

//------------------------------------------------------------------------------
void RGE_Land_Data_Entry::serializeObject(void)
{
  serialize<int32_t>(land_id);
  serialize<uint32_t>(terrain_type); //uint8_t
  serialize<int32_t>(land_avoidance_tiles);
  serialize<int32_t>(base_square_radius);
  serialize<uint8_t>(zone);
  serialize<uint8_t>(placement_type);
  serialize<int16_t>(Padding1);
  serialize<int32_t>(x);
  serialize<int32_t>(y);
  serialize<uint8_t>(amount_of_land_used_percent);
  serialize<uint8_t>(by_player_flag);
  serialize<int16_t>(Padding2);
  serialize<int32_t>(radius);
  serialize<int32_t>(fade);
  serialize<int32_t>(clumpiness_factor);
}

//------------------------------------------------------------------------------
RGE_Terrain_Data_Entry::RGE_Terrain_Data_Entry()
{
}

//------------------------------------------------------------------------------
RGE_Terrain_Data_Entry::~RGE_Terrain_Data_Entry()
{
}

//------------------------------------------------------------------------------
void RGE_Terrain_Data_Entry::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

//------------------------------------------------------------------------------
void RGE_Terrain_Data_Entry::serializeObject(void)
{
  serialize<int32_t>(terrain_percent);
  serialize<int32_t>(terrain_type);
  serialize<int32_t>(clumps);
  serialize<int32_t>(spacing);
  serialize<int32_t>(base_terrain_type);
  serialize<int32_t>(clumpiness_factor);
}

//------------------------------------------------------------------------------
RGE_Object_Data_Entry::RGE_Object_Data_Entry()
{
}

//------------------------------------------------------------------------------
RGE_Object_Data_Entry::~RGE_Object_Data_Entry()
{
}

//------------------------------------------------------------------------------
void RGE_Object_Data_Entry::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

//------------------------------------------------------------------------------
void RGE_Object_Data_Entry::serializeObject(void)
{
  serialize<int32_t>(obj_id);
  serialize<int32_t>(terrain);
  serialize<uint8_t>(group_flag);
  serialize<uint8_t>(scale_flag);
  serialize<int16_t>(Padding1);
  serialize<int32_t>(object_number_per_group);
  serialize<int32_t>(object_number_varience);
  serialize<int32_t>(number_of_groups);
  serialize<int32_t>(group_area);
  serialize<int32_t>(player_id);
  serialize<int32_t>(land_id);
  serialize<int32_t>(land_inner_radius);
  serialize<int32_t>(land_outer_radius);
}

//------------------------------------------------------------------------------
RGE_Elevation_Data_Entry::RGE_Elevation_Data_Entry()
{
}

//------------------------------------------------------------------------------
RGE_Elevation_Data_Entry::~RGE_Elevation_Data_Entry()
{
}

//------------------------------------------------------------------------------
void RGE_Elevation_Data_Entry::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

//------------------------------------------------------------------------------
void RGE_Elevation_Data_Entry::serializeObject(void)
{
  serialize<int32_t>(elevation_percent);
  serialize<int32_t>(elevation);
  serialize<int32_t>(clumps);
  serialize<int32_t>(spacing);
  serialize<int32_t>(base_terrain_type);
  serialize<int32_t>(base_elevation_type);
}

}
