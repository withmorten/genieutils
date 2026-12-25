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

#ifndef GENIE_DEADFISH_H
#define GENIE_DEADFISH_H

#include "genie/file/ISerializable.h"

namespace genie
{

namespace unit
{

/// Attributes for Unit of type >= DeadFish.
class RGE_Master_Moving_Object : public ISerializable
{
public:
  RGE_Master_Moving_Object();
  virtual ~RGE_Master_Moving_Object();
  virtual void setGameVersion(GameVersion gv);

  int16_t move_sprite = -1;
  int16_t run_sprite = -1;
  float turn_speed = 0;
  uint8_t size_class = 0;
  int16_t obj_trail_id = -1;
  uint8_t obj_trail_options = 0;
  float obj_trail_spacing = 0;
  uint8_t move_algorithem = 0;

  // All can change while playing
  float mTurnRadius = 0;
  float mTurnRadiusSpeed = 3.402823466e+38f;
  float mMaximumYawPerSecondMoving = 3.402823466e+38f;
  float mStationaryYawRevolutionTime = 0;
  float mMaximumYawPerSecondStationary = 3.402823466e+38f;
  float MinCollisionSizeMultiplier = 1.0f;

protected:
  virtual void serializeObject(void);
};

}

}

#endif // GENIE_DEADFISH_H
