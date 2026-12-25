/*
    genie/dat - A library for reading and writing data files of genie
               engine games.
    Copyright (C) 2011 - 2013  Armin Preiml
    Copyright (C) 2011 - 2022  Mikko "Tapsa" P
    Copyright (C) 2023  Manuel Winocur
    Copyright (C) 2024  Charles Harbord
    Copyright (C) 2024  Igor Djordjevic aka BugA_the_Great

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

#include "genie/dat/DatFile.h"

#include <fstream>
#include <vector>

#include "genie/Types.h"

namespace genie
{

float ISerializable::dat_internal_ver = 0.f;

//------------------------------------------------------------------------------
DatFile::DatFile() : compressor_(this)
{
}

//------------------------------------------------------------------------------
DatFile::~DatFile()
{
  unload();
}

//------------------------------------------------------------------------------
void DatFile::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(terrains);
  updateGameVersion(color_tables);
  updateGameVersion(sounds);
  updateGameVersion(sprites);
  updateGameVersion(effects);
  updateGameVersion(UnitLines);
  updateGameVersion(tasks);
  updateGameVersion(master_players);
  updateGameVersion(tech_tree);
  map.setGameVersion(gv);
  random_map.setGameVersion(gv);
  tech_tree_help.setGameVersion(gv);
}

//------------------------------------------------------------------------------
void DatFile::extractRaw(const char *inFile, const char *outFile)
{
  std::ifstream ifs;
  std::ofstream ofs;

  ifs.open(inFile, std::ios::binary);
  ofs.open(outFile, std::ios::binary);

  Compressor::decompress(ifs, ofs);

  ifs.close();
  ofs.close();
}

//------------------------------------------------------------------------------
void DatFile::setVerboseMode(bool verbose)
{
  verbose_ = verbose;
}

//------------------------------------------------------------------------------
void DatFile::serializeObject(void)
{
  compressor_.beginCompression();

  serialize(FileVersion, FILE_VERSION_SIZE);

  // Handle all different versions while in development.
  if (getGameVersion() == GV_C2) // 5.8
  {
    auto it = SupportedDatVersionsToGameVersion.find(FileVersion);
    if (it != SupportedDatVersionsToGameVersion.end())
    {
      setGameVersion(it->second);
    }
    else
    {
      std::cout << "Unsupported version " << FileVersion;
      std::cout << ". Aborting." << std::endl;
      compressor_.endCompression();
      return;
    }
  }
  else if (getGameVersion() == GV_Tapsa)
  {
    if ("VER 4.5" == FileVersion)
    {
      setGameVersion(GV_T8);
    }
    else
    {
      std::cout << "Unsupported version " << FileVersion;
      std::cout << ". Aborting." << std::endl;
      compressor_.endCompression();
      return;
    }
  }

  GameVersion gv = getGameVersion();
  int16_t count16;
  int32_t count32;

  if (gv >= GV_SWGB)
  {
    serializeSize<int16_t>(count16, master_players.size());
    serialize<int32_t>(WaypointSprite);
    serialize<int32_t>(MoveToSprite);
    serialize<int32_t>(GarrisonSound);
    serialize<int32_t>(UngarrisonSound);

    if (verbose_)
    {
      std::cout << "CivCount: " << count16 << std::endl;
      std::cout << "WaypointSprite: " << WaypointSprite << std::endl;
      std::cout << "MoveToSprite: " << MoveToSprite << std::endl;
      std::cout << "GarrisonSound: " << GarrisonSound << std::endl;
      std::cout << "UngarrisonSound: " << UngarrisonSound << std::endl;
    }
  }

  serializeSize<int16_t>(count16, terrains.size());
  serialize<int16_t>(terrain_size);

  if (verbose_)
  {
    std::cout << FileVersion;
    std::cout << std::endl << "TerRestrictionCount: " << count16 << std::endl;
    std::cout << "TerCount: " << terrain_size << std::endl;
  }

  serialize<int32_t>(FloatPtrTerrainTables, count16);

  if (gv >= GV_AoKA)
  {
    serialize<int32_t>(TerrainPassGraphicPointers, count16);
  }

  TerrainRestriction::setTerrainCount(terrain_size);
  serializeSub<TerrainRestriction>(terrains, count16);

  serializeSize<int16_t>(count16, color_tables.size());

  if (verbose_)
  {
    std::cout << "PlayerColours: " << count16 << std::endl;
  }

  serializeSub<RGE_Color_Table>(color_tables, count16);

  serializeSize<int16_t>(count16, sounds.size());

  if (verbose_)
  {
    std::cout << "Sounds: " << count16 << std::endl;
  }

  serializeSub<RGE_Sound>(sounds, count16);

  serializeSize<int16_t>(count16, sprites.size());
  if (gv < GV_AoE)
  {
    serializeSub<RGE_Sprite>(sprites, count16);
  }
  else
  {
    serialize<int32_t>(GraphicPointers, count16);
    serializeSubWithPointers<RGE_Sprite>(sprites, count16, GraphicPointers);
  }

  auto pos_cnt = tellg();
  if (verbose_)
  {
    std::cout << "Graphics: " << sprites.size() << std::endl;
  }
  serialize<ISerializable>(map);

  if (verbose_)
  {
    pos_cnt = tellg() - pos_cnt;
    std::cout << "Terrain block " << "(0x" << std::hex << pos_cnt;
    std::cout << " to 0x" << tellg() << std::dec << ") size " << pos_cnt << std::endl;
  }

  // This data seems to be needed only in AoE and RoR.
  // In later games it is removable.
  // It exists in Star Wars games too, but is not used.
  serialize<ISerializable>(random_map);

  serializeSize<int32_t>(count32, effects.size());

  if (verbose_)
  {
    std::cout << "Effects: " << count32 << std::endl;
  }

  serializeSub<RGE_Effect>(effects, count32);

  if (gv >= GV_SWGB) //pos: 0x111936
  {
    serializeSize<int16_t>(count16, UnitLines.size());
    serializeSub<UnitLine>(UnitLines, count16);
  }

  if (gv >= GV_AoK)
  {
    serializeSize<int32_t>(count32, tasks.size());

    if (verbose_)
    {
      std::cout << "Units: " << count32 << std::endl;
    }

    serializeSub<RGE_Task_List>(tasks, count32);
  }

  serializeSize<int16_t>(count16, master_players.size());

  if (verbose_)
  {
    std::cout << "Civs: " << count16 << std::endl;
  }

  serializeSub<RGE_Master_Player>(master_players, count16);

  if (gv >= GV_SWGB)
  {
    serialize<uint8_t>(TechsStartMarker);
  }

  serializeSize<int16_t>(count16, tech_tree.size());

  if (verbose_)
  {
    std::cout << "Techs: " << count16 << std::endl;
  }

  serializeSub<Tech_Tree>(tech_tree, count16);

  if (verbose_)
  {
    pos_cnt = tellg();
    std::cout << "TechTrees (before eof) (0x" << std::hex << pos_cnt;
  }

  if (gv >= GV_SWGB)
  {
    serialize<uint8_t>(TechsEndMarker);
  }

  if (gv >= GV_AoKA) // 9.38
  {
    serialize<int32_t>(time_slice);
    serialize<int32_t>(unit_kill_rate);
    serialize<int32_t>(unit_kill_total);
    serialize<int32_t>(unit_hit_point_rate);
    serialize<int32_t>(unit_hit_point_total);
    serialize<int32_t>(razing_kill_rate);
    serialize<int32_t>(razing_kill_total);

    serialize<ISerializable>(tech_tree_help);
  }

  if (verbose_)
  {
    pos_cnt = tellg() - pos_cnt;
    std::cout << " to 0x" << tellg() << std::dec << ") size " << pos_cnt << std::endl;
  }

  compressor_.endCompression();
}

//------------------------------------------------------------------------------
void DatFile::unload()
{
  FloatPtrTerrainTables.clear();
  TerrainPassGraphicPointers.clear();
  terrains.clear();
  color_tables.clear();
  sounds.clear();
  GraphicPointers.clear();
  sprites.clear();
  map.terrain_types.clear();
  map.border_types.clear();
  map.overlay_types.clear();
  map.SomeBytes.clear();
  map.SomeInt32.clear();
  random_map.maps.clear();
  effects.clear();
  UnitLines.clear();
  tasks.clear();
  master_players.clear();
  tech_tree.clear();
  tech_tree_help.tech_tree_ages.clear();
  tech_tree_help.tech_tree_buildings.clear();
  tech_tree_help.tech_tree_units.clear();
  tech_tree_help.tech_tree_techs.clear();
}

}
