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

#ifndef GENIE_GRAPHIC_H
#define GENIE_GRAPHIC_H
#include "genie/file/ISerializable.h"
#include "GraphicDelta.h"
#include "GraphicAttackSound.h"

namespace genie
{

class RGE_Sprite : public ISerializable
{
public:
  RGE_Sprite();
  virtual ~RGE_Sprite();
  virtual void setGameVersion(GameVersion gv);

  /// Returns the size of Name
  unsigned short getNameSize(void);

  /// These two name strings appear to be equal in all graphics, so the
  /// second one's use is unknown. Like the genie unit's internal name value,
  /// they are heavily abbreviated, such as "ARRG2NNE" meaning "Archery
  /// Range Fuedal Age (orth) European"
  std::string name = "";

  /// Returns the size of FileName
  unsigned short getName2Size(void);

  /// See Name
  std::string pict_name = "";
  std::string ParticleEffectName = "";

  /// Number of frames to skip
  int16_t FirstFrame = 0;

  union
  {
    /// SLP resource id
    int32_t resource_id = -1;
    int16_t ResourceIdS16;
  };

  //TODO
  uint8_t loaded = 0;
  uint8_t color_flag = 0;

  /// The layer describes order of graphics being rendered.
  /// Possible values: 0 (lowest layer) to 40 (highest layer)
  /// Graphics on a higher layer will be rendered above graphics of a lower
  /// layer. If graphics share the same layer, graphics will be displayed
  /// dependend on their map positions.
  ///
  uint8_t draw_level = 0;

  /// Setting this to 0 forces the player color to be blue.
  int16_t color_table = -1;

  /// .
  uint8_t transparent_picking_flag = 0;

  /// TODO: What kind of coordinates?
  std::vector<int16_t> box = {0, 0, 0, 0};

  int16_t main_sound = -1;
  uint32_t WwiseSoundID = 0;
  uint8_t micro_man_sound = 0;

  /// Number of frames per angle animation
  int16_t frame_num = 0;

  /// Number of angles tored in slp and also the number of extra structures.
  /// If there are more than 1 angle, AngleCount/2 - 1 frames will be
  /// mirrored. That means angles starting from south going clockwise to
  /// north are stored and the others will be mirrored.
  int16_t facet_num = 0;

  /// If this is over 0, the speed of the unit will be replaced with this.
  float base_speed = 0;

  /// Frame rate in seconds. (Delay between frames)
  float duration = 0;

  /// Time to wait until the animation sequence is started again.
  float pause_between_loops = 0;

  uint8_t flag = 0;
  int16_t id = -1;
  uint8_t mirror_flag = 0;
  uint8_t editor_flag = 0;

  std::vector<RGE_Picture_List> draw_list;
  std::vector<RGE_Sound_List> sound_list;

private:
  virtual void serializeObject(void);
};

}

#endif // GENIE_GRAPHIC_H
