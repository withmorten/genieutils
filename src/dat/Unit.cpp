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

#include "genie/dat/Unit.h"

namespace genie
{

//------------------------------------------------------------------------------
RGE_Master_Static_Object::RGE_Master_Static_Object() : attribute_held(3)
{
}

//------------------------------------------------------------------------------
RGE_Master_Static_Object::~RGE_Master_Static_Object()
{
}

//------------------------------------------------------------------------------
void RGE_Master_Static_Object::setGameVersion(GameVersion gv)
{
  ISerializable::setGameVersion(gv);

  updateGameVersion(damage_sprites);
  Moving.setGameVersion(gv);
  Action.setGameVersion(gv);
  Combat.setGameVersion(gv);
  Missile.setGameVersion(gv);
  Tribe_Combat.setGameVersion(gv);
  Tribe_Building.setGameVersion(gv);
}

//------------------------------------------------------------------------------
void RGE_Master_Static_Object::serializeObject(void)
{
  GameVersion gv = getGameVersion();

  //Type 10+
  if (gv < GV_AoEB && isOperation(OP_WRITE))
  {
    master_type /= 10;
  }
  serialize<uint8_t>(master_type); // 7 = 70 in AoE alphas etc
  if (gv < GV_AoEB && isOperation(OP_READ))
  {
    master_type *= 10;
  }

  int16_t name_len = 0;
  if (gv > GV_LatestTap && gv < GV_C2 || gv < GV_Tapsa || gv > GV_LatestDE2)
  {
    serializeSize<int16_t>(name_len, name);
  }
  serialize<int16_t>(id);
  if (gv <= GV_LatestDE2 && gv >= GV_C15)
  {
    serialize<int32_t>(string_id);
    serialize<int32_t>(string_id2);
  }
  else
  {
    serialize<int16_t>(LanguageDLLNameU16);
    string_id = LanguageDLLNameU16;
    if (gv >= GV_MATT)
    {
      serialize<int16_t>(LanguageDLLCreationU16);
      string_id2 = LanguageDLLCreationU16;
    }
  }
  serialize<int16_t>(object_group);
  serializePair<int16_t>(sprite, (gv >= GV_AoKB) ? false : true);
  serialize<int16_t>(death_sprite);
  serialize<int16_t>(undead_sprite);
  serialize<uint8_t>(undead_flag);
  serialize<int16_t>(hp);
  serialize<float>(los);
  serialize<uint8_t>(obj_max);
  serialize<float>(radius.x);
  serialize<float>(radius.y);
  serialize<float>(radius.z);
  serialize<int16_t>(created_sound);
  if (gv >= GV_AoKE3)
  {
    serialize<int16_t>(damage_sound);
  }
  serialize<int16_t>(death_spawn_obj_id);
  if (gv >= GV_T6 && gv <= GV_LatestTap || gv >= GV_C7 && gv <= GV_LatestDE2)
  {
    serialize<int16_t>(BloodUnitID);
  }
  serialize<uint8_t>(sort_number);
  serialize<uint8_t>(can_be_built_on);
  serialize<int16_t>(button_pict);
  serialize<uint8_t>(hide_in_scenario_editor);
  serialize<int16_t>(portrait_pict);
  serialize<uint8_t>(available);

  if (gv >= GV_AoK) // 11.48
  {
    serialize<uint8_t>(disabled);
  }

  if (gv >= GV_MIK)
  {
    serializePair<int16_t>(tile_req);
  }
  serializePair<int16_t>(center_tile_req); // Before AoE, this also contains side terrain.
  serializePair<float>(construction_radius);
  serialize<uint8_t>(elevation_flag);
  serialize<uint8_t>(fog_flag);
  serialize<int16_t>(terrain);
  serialize<uint8_t>(movement_type);
  serialize<int16_t>(attribute_max_amount);
  serialize<float>(attribute_rot);
  serialize<uint8_t>(area_effect_object_level);
  serialize<uint8_t>(combat_level);
  serialize<uint8_t>(select_level);
  serialize<uint8_t>(map_draw_level);
  serialize<uint8_t>(unit_level);
  serialize<float>(multiple_attribute_mod);
  serialize<uint8_t>(map_color);
  if (gv >= GV_AoEB) // 7.04
  {
    serialize<int32_t>(help_string_id);
    serialize<int32_t>(help_page_id);

    if (gv < GV_C30 || gv > GV_LatestDE2)
    {
      Tribe_Combat.TrainLocations.resize(1);
      serialize<int32_t>(Tribe_Combat.TrainLocations.front().hotkey_id);
    }

    serialize<uint8_t>(recyclable);
    serialize<uint8_t>(track_as_resource);
    serialize<uint8_t>(create_doppleganger_on_death);
    serialize<uint8_t>(resource_group);

    if (gv >= GV_AoKE3) // 9.15
    {
      serialize<uint8_t>(occlusion_flag);
      if (gv >= GV_AoKA) // 9.53
      {
        serialize<uint8_t>(obstruction_type);
        serialize<uint8_t>(obstruction_class); // 9.56
        if (gv >= GV_TC)                      // 11.55
        {
          serialize<uint8_t>(object_flags);
          serialize<uint8_t>(Civilization);
          serialize<int16_t>(Nothing);
        }
      }
    }
    else if (gv >= GV_T7 && gv <= GV_LatestTap)
    {
      serialize<uint8_t>(obstruction_type);
      serialize<uint8_t>(obstruction_class);
    }

    serialize<uint8_t>(draw_flag);
    serialize<uint8_t>(draw_color);
    serialize<float>(outline_radius.x);
    serialize<float>(outline_radius.y);
    serialize<float>(outline_radius.z);

    if (gv >= GV_CK && gv <= GV_LatestDE2)
    {
      // This data is for scenario triggers.
      int32_t data = -2;
      serialize<int32_t>(data);
      data = 0;
      serialize<int32_t>(data);
    }
  }

  serializeSub<ResourceStorage>(attribute_held, 3);

  uint8_t damage_graphic_count;
  serializeSize<uint8_t>(damage_graphic_count, damage_sprites.size());
  serializeSub<unit::RGE_Damage_Sprite_Info>(damage_sprites, damage_graphic_count);

  serialize<int16_t>(selected_sound);
  serialize<int16_t>(death_sound);
  if (gv >= GV_C4 && gv <= GV_LatestDE2)
  {
    serialize<uint32_t>(WwiseTrainSoundID);
    serialize<uint32_t>(WwiseDamageSoundID);
    serialize<uint32_t>(WwiseSelectionSoundID);
    serialize<uint32_t>(WwiseDyingSoundID);
  }
  serialize<uint8_t>(attack_reaction);
  serialize<uint8_t>(convert_terrain_flag);

  if (gv > GV_LatestTap && gv < GV_C2 || gv < GV_Tapsa || gv > GV_LatestDE2)
  {
    serialize(name, name_len);

    if (gv >= GV_SWGB)
    {
      serializeSize<int16_t>(name_len, Name2);
      serialize(Name2, name_len);

      serialize<int16_t>(Unitline);
      serialize<uint8_t>(MinTechLevel);
    }
  }
  else
  {
    serializeDebugString(name);
  }

  if (gv >= GV_AoE) // 7.12
  {
    serialize<int16_t>(copy_id);
  }

  if (gv >= GV_AoKA) // 9.49
  {
    serialize<int16_t>(base_id);
  }

  if (gv >= GV_T5 && gv <= GV_LatestTap)
  {
    serialize<int16_t>(TelemetryID);
  }

  if (master_type == UT_Tribe_Tree_Old)
  {
    return;
  }

  if (master_type >= UT_Animated)
  {
    serialize<float>(speed);
  }
  else
  {
    return;
  }

  if (master_type >= UT_Moving)
  {
    serialize<ISerializable>(Moving);
  }

  if (master_type >= UT_Action)
  {
    serialize<ISerializable>(Action);
  }

  if (master_type >= UT_Combat)
  {
    serialize<ISerializable>(Combat);
  }

  if (master_type == UT_Missile)
  {
    serialize<ISerializable>(Missile);
  }

  if (master_type >= UT_Tribe_Combat)
  {
    serialize<ISerializable>(Tribe_Combat);
  }

  if (master_type == UT_Tribe_Building)
  {
    serialize<ISerializable>(Tribe_Building);
  }
}

}
