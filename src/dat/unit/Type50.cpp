/*
    genie/dat - A library for reading and writing data files of genie
               engine games.
    Copyright (C) 2011 - 2013  Armin Preiml
    Copyright (C) 2011 - 2023  Mikko "Tapsa" P
    Copyright (C) 2023  Manuel Winocur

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

#include "genie/dat/unit/Type50.h"

namespace genie
{

namespace unit
{

RGE_Master_Combat_Object::RGE_Master_Combat_Object() //: Bird()
{
}

RGE_Master_Combat_Object::~RGE_Master_Combat_Object()
{
}

//------------------------------------------------------------------------------
void RGE_Master_Combat_Object::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(weapon);
  updateGameVersion(armor);
}

void RGE_Master_Combat_Object::serializeObject(void)
{
  GameVersion gv = getGameVersion();
  if (gv < GV_TC // 11.52
    && (gv > GV_LatestTap || gv < GV_T3))
  {
    serialize<uint8_t>(BaseArmorU8);
    base_armor = BaseArmorU8;
  }
  else
  {
    serialize<int16_t>(base_armor);
  }

  int16_t attack_count;
  serializeSize<int16_t>(attack_count, weapon.size());
  serializeSub<unit::RGE_Armor_Weapon_Info>(weapon, attack_count);

  serializeSize<int16_t>(attack_count, armor.size());
  serializeSub<unit::RGE_Armor_Weapon_Info>(armor, attack_count);

  serialize<int16_t>(defense_terrain_bonus);
  if (gv <= GV_LatestDE2 && gv >= GV_C16)
  {
    serialize<float>(BonusDamageResistance);
  }
  serialize<float>(weapon_range);
  serialize<float>(area_effect_range);
  serialize<float>(speed_of_attack);
  serialize<int16_t>(missile_id);
  serialize<int16_t>(base_hit_chance);
  serialize<uint8_t>(break_off_combat); // Not used anymore
  serialize<int16_t>(fire_missile_at_frame);
  serialize<float>(weapon_offset, 3);
  serialize<uint8_t>(area_effect_level);
  serialize<float>(minimum_weapon_range);

  if (gv >= GV_AoKB) // 10.36
  {
    serialize<float>(missed_missile_spread);
  }

  serialize<int16_t>(fight_sprite);
  if (gv >= GV_AoEB) // 7.01
  {
    serialize<int16_t>(orig_armor);
    serialize<int16_t>(orig_weapon);
    serialize<float>(orig_weapon_range);
    serialize<float>(orig_speed_of_attack);
    if (gv <= GV_LatestDE2 && gv >= GV_C20)
    {
      serialize<float>(BlastDamage);
      if (gv >= GV_C22)
      {
        serialize<float>(DamageReflection);
        serialize<float>(FriendlyFireDamage);
        if (gv >= GV_C27)
        {
          serialize<int16_t>(InterruptFrame);
          serialize<float>(GarrisonFirepower);
          serialize<int16_t>(AttackGraphic2);
        }
      }
    }
  }
}

}

}
