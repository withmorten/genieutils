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

#include "genie/dat/unit/DeadFish.h"

namespace genie
{

namespace unit
{

RGE_Master_Moving_Object::RGE_Master_Moving_Object() //: Unit()
{
}

RGE_Master_Moving_Object::~RGE_Master_Moving_Object()
{
}

//------------------------------------------------------------------------------
void RGE_Master_Moving_Object::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

void RGE_Master_Moving_Object::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  serialize<int16_t>(move_sprite);
  serialize<int16_t>(run_sprite);
  serialize<float>(turn_speed);
  serialize<uint8_t>(size_class);
  serialize<int16_t>(obj_trail_id);
  serialize<uint8_t>(obj_trail_options);
  serialize<float>(obj_trail_spacing);
  serialize<uint8_t>(move_algorithem);

  if (gv >= GV_AoKB) // 10.28
  {
    serialize<float>(mTurnRadius);
    serialize<float>(mTurnRadiusSpeed);
    serialize<float>(mMaximumYawPerSecondMoving);
    serialize<float>(mStationaryYawRevolutionTime);
    serialize<float>(mMaximumYawPerSecondStationary);

    if (gv <= GV_LatestDE2 && gv >= GV_C14)
    {
      serialize<float>(MinCollisionSizeMultiplier);
    }
  }
}

}

}
