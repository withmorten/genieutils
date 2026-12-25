/*
    geniedat - A library for reading and writing data files of genie
               engine games.
    Copyright (C) 2015 - 2021  Mikko "Tapsa" P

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

#ifndef GENIE_TERRAINCOMMON_H
#define GENIE_TERRAINCOMMON_H
#include "genie/file/ISerializable.h"

namespace genie
{

class RGE_TOB_Picts : public ISerializable
{
public:
  RGE_TOB_Picts();
  virtual ~RGE_TOB_Picts();
  virtual void setGameVersion(GameVersion gv);

  int16_t count = 0;
  int16_t animations = 0;
  int16_t shape_index = 0;

private:
  virtual void serializeObject(void);
};

class SharedTerrain : public ISerializable
{
public:
  // Was 17 before increased to 19.
  static const unsigned short TILE_TYPE_COUNT = 19;

  uint8_t loaded = 0; //must be one or the game will crash
  uint8_t random = 0;

  virtual unsigned short getNameSize(void) = 0;

  /// Internal long name
  std::string name = "";
  /// Internal SLP name
  std::string pict_name = "";
  int32_t resource_id = -1;
  int32_t shape = 0;
  int32_t sound = -1;

  std::vector<uint8_t> map_color = {0, 0, 0};

  uint8_t is_animated = 0;
  int16_t animation_frames = 0; // # of frames to animate through
  int16_t pause_frames = 0;      // # of frames to pause animation after last frame is drawn
  float interval = 0;          // time between frames
  float pause_between_loops = 0; // time to pause after last frame
  int16_t frame = 0;           // the current frame (includes animation & pause frames)
  int16_t draw_frame = 0;       // the current frame to draw
  float animate_last = 0;       // last time animation frame was changed
  uint8_t frame_changed = 0;    // has the DrawFrame changed since terrain was drawn?
  uint8_t drawn = 0;
};

}

#endif // GENIE_TERRAINCOMMON_H
