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

#include "genie/dat/Graphic.h"
#include <string.h>

#include <iostream>

namespace genie
{

RGE_Sprite::RGE_Sprite()
{
}

RGE_Sprite::~RGE_Sprite()
{
}

//------------------------------------------------------------------------------
void RGE_Sprite::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(draw_list);
  updateGameVersion(sound_list);
}

unsigned short RGE_Sprite::getNameSize()
{
  if (getGameVersion() < GV_SWGB)
  {
    return 21;
  }
  else
  {
    return 25;
  }
}

unsigned short RGE_Sprite::getName2Size()
{
  if (getGameVersion() < GV_SWGB)
  {
    return 13;
  }
  else
  {
    return 25;
  }
}

void RGE_Sprite::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  if (gv > GV_LatestTap && gv < GV_C2 || gv < GV_Tapsa || gv > GV_LatestDE2)
  {
    serialize(name, getNameSize());
    serialize(pict_name, getName2Size());
  }
  else
  {
    serializeDebugString(name);
    serializeDebugString(pict_name);
    if (gv >= GV_C5 && gv <= GV_LatestDE2)
    {
      serializeDebugString(ParticleEffectName);
    }
    if (gv >= GV_T3 && gv < GV_C2)
    {
      serialize<int16_t>(FirstFrame);
    }
  }

  if (gv < GV_TEST)
  {
    serialize<int16_t>(ResourceIdS16);
    resource_id = ResourceIdS16;
  }
  else
  {
    serialize<int32_t>(resource_id);
  }
  serialize<uint8_t>(loaded);     // Unused
  serialize<uint8_t>(color_flag); // Unused
  serialize<uint8_t>(draw_level);
  serialize<int16_t>(color_table);
  serialize<uint8_t>(transparent_picking_flag);

  serialize<int16_t>(box, 4);

  int16_t delta_count;
  serializeSize<int16_t>(delta_count, draw_list.size());
  serialize<int16_t>(main_sound);
  if (gv >= GV_C4 && gv <= GV_LatestDE2)
  {
    serialize<uint32_t>(WwiseSoundID);
  }
  serialize<uint8_t>(micro_man_sound);
  serialize<int16_t>(frame_num);
  serialize<int16_t>(facet_num);
  serialize<float>(base_speed);
  serialize<float>(duration);
  serialize<float>(pause_between_loops);
  serialize<uint8_t>(flag);
  serialize<int16_t>(id);
  serialize<uint8_t>(mirror_flag);

  if (gv >= GV_AoKB) // 10.72
  {
    serialize<uint8_t>(editor_flag); // A sprite editor thing
  }

  serializeSub<RGE_Picture_List>(draw_list, delta_count);

  if (micro_man_sound != 0)
  {
    if (isOperation(OP_WRITE) && sound_list.size() != facet_num)
    {
      std::cerr << "Warning: Size mismatch between angle sounds and angles!" << std::endl;
      //Be naughty and force the size to be correct.
      sound_list.resize(facet_num, sound_list.front());
    }

    serializeSub<RGE_Sound_List>(sound_list, facet_num);
  }
}

}
