/*
    geniedat - A library for reading and writing data files of genie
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

#ifndef GENIE_TERRAINPASSGRAPHIC_H
#define GENIE_TERRAINPASSGRAPHIC_H
#include "genie/file/ISerializable.h"

namespace genie
{

class RGE_Extra_Terrain_Table : public ISerializable
{
public:
  RGE_Extra_Terrain_Table();
  virtual ~RGE_Extra_Terrain_Table();
  virtual void setGameVersion(GameVersion gv);

  int32_t exit_tile_sprite_id = -1;
  int32_t enter_tile_sprite_id = -1;
  int32_t walk_tile_sprite_id = -1;
  union
  {
    int32_t walk_sprite_rate = 0;
    float WalkSpriteRateF;
  };

private:
  virtual void serializeObject(void);
};

}

#endif // GENIE_TERRAINPASSGRAPHIC_H
