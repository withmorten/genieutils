/*
    genie/dat - A library for reading and writing data files of genie
               engine games.
    Copyright (C) 2011 - 2013  Armin Preiml
    Copyright (C) 2011 - 2022  Mikko "Tapsa" P
    Copyright (C) 2024  Charles Harbord
    Copyright (C) 2024  Igor Djordjevic aka BugA_the_Great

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

#include "genie/dat/unit/Creatable.h"

namespace genie
{

namespace unit
{

TRIBE_Master_Combat_Object::TRIBE_Master_Combat_Object() : //Type50(),
  build_inventory(3)
{
}

TRIBE_Master_Combat_Object::~TRIBE_Master_Combat_Object()
{
}

//------------------------------------------------------------------------------
void TRIBE_Master_Combat_Object::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(TrainLocations);
}

unsigned short TRIBE_Master_Combat_Object::getResourceCostsSize()
{
  return 3;
}

void TRIBE_Master_Combat_Object::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  serializeSub<ResourceCost>(build_inventory, 3);

  if (gv >= GV_C29 && gv <= GV_LatestDE2)
  {
    int16_t train_location_count;
    serializeSize<int16_t>(train_location_count, TrainLocations.size());
    serializeSub<TrainLocation>(TrainLocations, train_location_count);
  }
  else
  {
    serializeSub<TrainLocation>(TrainLocations, 1);
  }

  if (gv >= GV_AoEB) // 7.01
  {
    if (gv >= GV_AoKE3) // 9.07
    {
      serialize<float>(rear_attack_modifier);
      serialize<float>(flank_attack_modifier);
      serialize<uint8_t>(tribe_unit_type);

      if (gv >= GV_AoKB)
      {
        serialize<uint8_t>(hero_flag);        // 10.49
        serialize<int32_t>(garrison_sprite); // 10.73

        if (gv <= GV_LatestDE2 && gv >= GV_C13)
        {
          serialize<int16_t>(SpawningGraphic);
          serialize<int16_t>(UpgradeGraphic);

          if (gv >= GV_C16)
          {
            if (gv >= GV_C17)
            {
              serialize<int16_t>(HeroGlowGraphic);
              if (gv >= GV_C26)
              {
                serialize<int16_t>(IdleAttackGraphic);
              }
            }
            serialize<float>(MaxCharge);
            serialize<float>(RechargeRate);
            serialize<int16_t>(ChargeEvent);
            serialize<int16_t>(ChargeType);

            if (gv >= GV_C19)
            {
              if (gv >= GV_C23)
              {
                serialize<int16_t>(ChargeTarget);
                if (gv >= GV_C24)
                {
                  if (gv >= GV_C25)
                  {
                    serialize<int32_t>(ChargeProjectileUnit);
                    serialize<uint8_t>(AttackPriority);
                    serialize<float>(InvulnerabilityLevel);
                  }
                  serialize<int16_t>(ButtonIconID);
                  serialize<int32_t>(ButtonShortTooltipID);
                  serialize<int32_t>(ButtonExtendedTooltipID);
                  serialize<int16_t>(ButtonHotkeyAction);
                }
              }
              serialize<float>(MinConversionTimeMod);
              serialize<float>(MaxConversionTimeMod);
              serialize<float>(ConversionChanceMod);
            }
          }
        }
      }

      serialize<float>(volley_fire_amount);
      serialize<uint8_t>(max_attacks_in_volley);
      serialize<float>(volley_spread, 3);
      serialize<int32_t>(volley_missile_id); // 9.08
      // 9.2
      {
        serialize<int32_t>(special_attack_sprite_id);
        serialize<uint8_t>(special_attack_flag);
      }
    }
    serialize<int16_t>(orig_pierce_armor);
  }
}

}

}
