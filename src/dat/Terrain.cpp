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

#include "genie/dat/Terrain.h"

namespace genie
{

unsigned short RGE_Tile_Set::terrain_count_ = 0;
;
//------------------------------------------------------------------------------
RGE_Tile_Set::RGE_Tile_Set() :
  tiles(TILE_TYPE_COUNT),
  obj_types(TERRAIN_UNITS_SIZE),
  obj_density(TERRAIN_UNITS_SIZE),
  TerrainUnitMaskedDensity(TERRAIN_UNITS_SIZE),
  obj_placement_flag(TERRAIN_UNITS_SIZE)
{
}

//------------------------------------------------------------------------------
RGE_Tile_Set::~RGE_Tile_Set()
{
}

void RGE_Tile_Set::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  if (gv != GV_CCV && gv != GV_CCV2 && gv != GV_TCV)
  {
    borders.resize(getTerrainCount(gv), 0);
  }
}

//------------------------------------------------------------------------------
void RGE_Tile_Set::setTerrainCount(unsigned short cnt)
{
  terrain_count_ = cnt;
}

//------------------------------------------------------------------------------
unsigned short RGE_Tile_Set::getTerrainCount(GameVersion gv)
{
  if (terrain_count_)
  {
    return terrain_count_;
  }

  if (gv == GV_SWGB || gv == GV_CC)
  {
    return 55;
  }

  if (gv == GV_CCV || gv == GV_CCV2 || gv == GV_TCV)
  {
    return 252;
  }

  if (gv >= GV_T2 && gv <= GV_LatestTap)
  {
    return 96;
  }

  if (gv >= GV_C8 && gv <= GV_LatestDE2)
  {
    return 200;
  }

  if (gv >= GV_C2 && gv <= GV_C7)
  {
    return 110;
  }

  if (gv == GV_Cysion)
  {
    return 100;
  }

  if (gv == GV_TC)
  {
    return 42;
  }
  return 32;
}

//------------------------------------------------------------------------------
unsigned short RGE_Tile_Set::getNameSize()
{
  if (getGameVersion() >= GV_SWGB)
  {
    return 17;
  }
  else
  {
    return 13;
  }
}

//------------------------------------------------------------------------------
void RGE_Tile_Set::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  serialize<uint8_t>(loaded);
  serialize<uint8_t>(random);

  if (gv > GV_LatestTap && gv < GV_C2 || gv < GV_Tapsa || gv > GV_LatestDE2)
  {
    serialize(name, getNameSize());
    serialize(pict_name, getNameSize());
  }
  else
  {
    if (gv >= GV_T2 && gv < GV_C2 || gv >= GV_C8 && gv <= GV_LatestDE2)
    {
      serialize<uint8_t>(IsWater);
      serialize<uint8_t>(HideInEditor);
      serialize<int32_t>(StringID);
    }
    if (gv >= GV_T2 && gv < GV_C2)
    {
      serialize<int16_t>(BlendPriorityS16);
      serialize<int16_t>(BlendTypeS16);

      draw_level = BlendPriorityS16;
      draw_class = BlendTypeS16;
    }
    serializeDebugString(name);
    serializeDebugString(pict_name);
  }

  if (gv >= GV_AoEB)
  {
    serialize<int32_t>(resource_id);
  }
  serialize<int32_t>(shape);
  serialize<int32_t>(sound);
  if (gv <= GV_LatestDE2)
  {
    if (gv >= GV_C6)
    {
      if (gv >= GV_C11)
      {
        serialize<uint32_t>(WwiseSoundID);
      }
      serialize<uint32_t>(WwiseSoundStopID);
    }
  }

  if (gv >= GV_AoKB)
  {
    serialize<int32_t>(draw_level);
    serialize<int32_t>(draw_class);

    if (gv >= GV_C3 && gv <= GV_LatestDE2)
    {
      serializeDebugString(OverlayMaskName);
    }
  }

  serialize<uint8_t>(map_color, 3);
  serializePair<uint8_t>(map_cliff_color);
  serialize<uint8_t>(passable_terrain);
  serialize<uint8_t>(impassable_terrain);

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

  serializeSub<RGE_TOB_Picts>(tiles, TILE_TYPE_COUNT);
  serialize<int16_t>(terrain_to_draw);
  serializePair<int16_t>(rows_cols);
  if (gv >= GV_C8 && gv <= GV_LatestDE2)
  {
    serialize<int16_t>(TerrainUnitMaskedDensity, TERRAIN_UNITS_SIZE);
  }
  else
  {
    if (isOperation(OP_READ))
    {
      switch (gv)
      {
        case GV_CCV:
        case GV_CCV2: serialize<int16_t>(borders, 55); break;
        case GV_TCV:  serialize<int16_t>(borders, 42); break;
        default:      serialize<int16_t>(borders, getTerrainCount(gv)); break;
      }
    }
    else
    {
      serialize<int16_t>(borders, borders.size());
    }
  }
  serialize<int16_t>(obj_types, TERRAIN_UNITS_SIZE);
  serialize<int16_t>(obj_density, TERRAIN_UNITS_SIZE);
  serialize<uint8_t>(obj_placement_flag, TERRAIN_UNITS_SIZE);
  serialize<int16_t>(num_obj_type);

  if (gv < GV_SWGB)
  {
    serialize<int16_t>(Phantom);
  }
}

}
