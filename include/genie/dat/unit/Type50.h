/*
    geniedat - A library for reading and writing data files of genie
               engine games.
    Copyright (C) 2011 - 2013  Armin Preiml
    Copyright (C) 2011 - 2021  Mikko "Tapsa" P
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

#ifndef GENIE_TYPE50_H
#define GENIE_TYPE50_H

#include "genie/file/ISerializable.h"
#include "AttackOrArmor.h"

namespace genie
{

namespace unit
{

class RGE_Master_Combat_Object : public ISerializable
{
public:
  RGE_Master_Combat_Object();
  virtual ~RGE_Master_Combat_Object();
  virtual void setGameVersion(GameVersion gv);

  union
  {
    int16_t base_armor = 1000;
    uint8_t BaseArmorU8;
  };
  std::vector<unit::RGE_Armor_Weapon_Info> weapon;
  std::vector<unit::RGE_Armor_Weapon_Info> armor;
  int16_t defense_terrain_bonus = -1;
  float BonusDamageResistance = 0;
  float weapon_range = 0;
  float area_effect_range = 0;
  float speed_of_attack = 0;
  int16_t missile_id = -1;

  /// Percentage value determining the probability of an attack hiting
  int16_t base_hit_chance = 0;

  /// Used in AoE/RoR for towers.
  uint8_t break_off_combat = 0;
  int16_t fire_missile_at_frame = 0;

  std::vector<float> weapon_offset = {0, 0, 0};

  uint8_t area_effect_level = 0;
  float minimum_weapon_range = 0;
  float missed_missile_spread = 0;
  int16_t fight_sprite = -1;
  int16_t AttackGraphic2 = -1;
  int16_t orig_armor = 0;
  int16_t orig_weapon = 0;
  float orig_weapon_range = 0;
  float orig_speed_of_attack = 0;
  float BlastDamage = 0;
  float FriendlyFireDamage = 1;
  float DamageReflection = 0;
  int16_t InterruptFrame = -1;
  float GarrisonFirepower = 0;

protected:
  virtual void serializeObject(void);
};

}

}

#endif // GENIE_TYPE50_H
