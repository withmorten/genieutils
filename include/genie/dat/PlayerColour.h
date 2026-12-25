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

#ifndef GENIE_PLAYERCOLOUR_H
#define GENIE_PLAYERCOLOUR_H
#include "genie/file/ISerializable.h"

namespace genie
{

class RGE_Color_Table : public ISerializable
{
public:
  RGE_Color_Table();
  virtual ~RGE_Color_Table();
  virtual void setGameVersion(GameVersion gv);

  union
  {
    int32_t id = -1;
    int16_t IdS16;
  };
  union
  {
    int32_t MiniMapColor1 = 0;
    uint8_t MinimapColorU8;
  };

  // AoE 2 variables

  int32_t ColorTransformBase = 0;
  int32_t UnitOutlineColor = 0;
  int32_t SelectionColor1 = 0;
  int32_t SelectionColor2 = 0;
  int32_t MiniMapColor2 = 0;
  int32_t MiniMapColor3 = 0;

  /// Reference to PlayerColour, often itself
  int32_t reference_id = -1;

  // AoE 1 variables

  static const unsigned short NAME_SIZE = 30;
  std::string color_table_name = "";

  /// Intended to replace filename, but never actually made so.
  int16_t resource_id = 0;

  /// 0 transform, 1 transform player color, 2 shadow, 3 translucent
  uint8_t type = 1;

private:
  virtual void serializeObject(void);
};

}

#endif // GENIE_PLAYERCOLOUR_H
