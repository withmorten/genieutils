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

#include "genie/dat/unit/Projectile.h"

namespace genie
{

namespace unit
{

RGE_Master_Missile_Object::RGE_Master_Missile_Object() //: Type50()
{
}

RGE_Master_Missile_Object::~RGE_Master_Missile_Object()
{
}

//------------------------------------------------------------------------------
void RGE_Master_Missile_Object::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);
}

void RGE_Master_Missile_Object::serializeObject(void)
{
  serialize<uint8_t>(missile_type);
  serialize<uint8_t>(targetting_type);
  serialize<uint8_t>(missile_hit_info);
  serialize<uint8_t>(missile_die_info);
  serialize<uint8_t>(area_effect_specials);
  serialize<float>(ballistics_ratio);
}

}

}
