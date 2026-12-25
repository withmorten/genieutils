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

#ifndef GENIE_UNIT_H
#define GENIE_UNIT_H
#include "genie/file/ISerializable.h"
#include "unit/DamageGraphic.h"
#include "UnitCommand.h"
#include "unit/AttackOrArmor.h"
#include "unit/TrainLocation.h"
#include "unit/DeadFish.h"
#include "unit/Bird.h"
#include "unit/Type50.h"
#include "unit/Projectile.h"
#include "unit/Creatable.h"
#include "unit/Building.h"
#include "ResourceUsage.h"

namespace genie
{

/// Available unit types
enum UnitType
{
  /// Basic units like rubble and flares.
  UT_Static = 10,

  /// Trees, used to be 90?
  UT_Tribe_Tree = 15,

  /// With Speed but mostly flags.
  UT_Animated = 20,

  /// Only one unit has this type. AOK, DOPL (id 243) same properties as UT_Flag
  UT_Doppleganger = 25,

  /// Dead and fish units. It seems to be unused in SWGB as units just explode
  /// and do not leave carcasses.
  UT_Moving = 30,

  /// Only birds in aoe and ror are of this type.
  UT_Action = 40,

  /// Shared class inherited by combat objects.
  UT_Combat = 50,

  /// Projectiles
  UT_Missile = 60,

  /// Units that can be created or trained like Army, Villagers and Ships.
  UT_Tribe_Combat = 70,

  /// Buildings
  UT_Tribe_Building = 80,

  /// Trees in aoe and ror are of this type
  UT_Tribe_Tree_Old = 90
};

//------------------------------------------------------------------------------
/// Stores properties of genie units.
//
class RGE_Master_Static_Object : public ISerializable
{
public:
  RGE_Master_Static_Object();
  virtual ~RGE_Master_Static_Object();
  virtual void setGameVersion(GameVersion gv);

  /// See enum UnitType
  uint8_t master_type = 10;

  int16_t id = -1;

  union
  {
    /// ID of the name string stored in the language.dll file
    int32_t string_id = 5000;
    int16_t LanguageDLLNameU16;
  };
  union
  {
    /// ID of the name string stored in the language.dll file
    int32_t string_id2 = 6000;
    int16_t LanguageDLLCreationU16;
  };

  /// Class that gives certain properties
  int16_t object_group = -1;

  /// Default standing graphic
  std::pair<int16_t, int16_t> sprite = {-1, -1};

  /// Graphic shown while the units is dying.
  int16_t death_sprite = -1;
  int16_t undead_sprite = -1;

  /// Enables undead state
  uint8_t undead_flag = 0;

  /// Unit's hit points
  int16_t hp = 1;

  /// Default line of sight measured in tiles
  float los = 2;

  /// Maximum number of units that can be garrisonned at the same time.
  uint8_t obj_max = 0;

  /// Collision detection area taken by the unit.
  /// No other unit can move into this area except flying units.
  XYZF radius = {0, 0, 0};

  /// Sound played when the unit is created
  int16_t created_sound = -1;
  int16_t damage_sound = -1;
  uint32_t WwiseTrainSoundID = 0;
  uint32_t WwiseDamageSoundID = 0;

  /// ID of the unit to change to when this one dies.
  int16_t death_spawn_obj_id = -1;
  int16_t BloodUnitID = -1;

  uint8_t sort_number = 0;

  uint8_t can_be_built_on = 0;

  /// ID of the icon shown at the bottom when selected or when building
  int16_t button_pict = -1;

  /// If true, unit can not be placed in the editor
  uint8_t hide_in_scenario_editor = 0;

  int16_t portrait_pict = -1; // Always -1

  uint8_t available = 1;
  uint8_t disabled = 0;
  std::pair<int16_t, int16_t> tile_req = {-1, -1};
  std::pair<int16_t, int16_t> center_tile_req = {-1, -1};
  std::pair<float, float> construction_radius = {0.f, 0.f};
  uint8_t elevation_flag = 0;
  uint8_t fog_flag = 0;

  /// ID of terrain restrictions that are imposed on the unit.
  int16_t terrain = 0;

  /// Bool which determines wheter the unit can fly.
  uint8_t movement_type = 0;

  /// How much resources this unit is able to carry
  int16_t attribute_max_amount = 0;

  float attribute_rot = 0;
  uint8_t area_effect_object_level = 0;
  uint8_t combat_level = 0;
  uint8_t select_level = 0;

  /**
   * \brief Defines if and how a unit is shown on the minimap.
   *
   * Following values are known to work:
   *
   * - 0 does not place a dot on the mini-map. Eye candy, resources,
   *     fish traps, OUTLWs, and farms have this value
   * - 1 places a square dot on the min-map for the unit. When the unit is
   *     selected, the dot will turn white
   * - 2 places a diamond-shaped dot on the mini-map for the unit. When the unit
   *     is selected, the dot will turn white
   * - 3 places a diamond-shaped dot on the mini-map for the unit. When the unit
   *     is selected, the dot remains the player's color.
   * - 4 places a larger black spot on the minimap which does not follow the
   *     unit. Whenever you open the chat box (enter) and close it, the black
   *     spots will move to the unit on the minimap. No blinking occurs when
   *     the unit is attacked. Both allied and enemy units are visible in the
   *     black area on the minimap. CLF units have this value and a brown spot
   *     is placed instead.
   * - 5 does the same thing as “4”
   * - 6 does not place a dot on the minimap
   * - 7-9 does the same thing as “6”
   * - 10 does the same thing as “6”. Hawks, macaws, and flying dogs have
   *      this value.
   */
  uint8_t map_draw_level = 0;

  uint8_t unit_level = 0; // Page for Build button: 2 = Page 1, 10 = Page 2, ?11 = Page 3?
  float multiple_attribute_mod = 0;
  uint8_t map_color = 0;
  int32_t help_string_id = 105000;
  int32_t help_page_id = 155000;
  uint8_t recyclable = 0;
  uint8_t track_as_resource = 0;
  uint8_t create_doppleganger_on_death = 0;
  uint8_t resource_group = 0;
  uint8_t occlusion_flag = 0;

  /// values for ObstructionType
  /// 0 farm, gate, dead bodies, town center
  /// 2 buildings, gold mine
  /// 3 berserk, flag x
  /// 5 units
  /// 10 mountain(matches selction mask)
  uint8_t obstruction_type = 0;

  /// 0 default, 1+ above
  uint8_t obstruction_class = 0;
  uint8_t object_flags = 0;
  /// Seems to be used only in SWGB/CC
  uint8_t Civilization = 0;
  int16_t Nothing = 0;

  /**
   * 1.HP Bar on, selection shadow (permanent darker outline in editor only, disappears in game)
   * 2.HP Bar on, normal outline
   * 3.HP Bar off, selection shadow
   * 4.HP Bar off, normal outline
   * Note: this doe not work with all units
   */
  uint8_t draw_flag = 1;
  uint8_t draw_color = 52;
  XYZF outline_radius = {0, 0, 0};

  typedef Attribute_Cost<int16_t, float, uint8_t> ResourceStorage;

  /// Resource cost of a unit
  std::vector<ResourceStorage> attribute_held;

  std::vector<unit::RGE_Damage_Sprite_Info> damage_sprites;

  /// Sound that is played when this unit is selected
  int16_t selected_sound = -1;
  int16_t death_sound = -1;
  uint32_t WwiseSelectionSoundID = 0;
  uint32_t WwiseDyingSoundID = 0;
  uint8_t attack_reaction = 0;
  uint8_t convert_terrain_flag = 0;
  std::string name = "";
  std::string Name2 = "";

  /// MinGameVersion: SWGB
  int16_t Unitline = -1;

  /// MinGameVersion: SWGB
  uint8_t MinTechLevel = -1;

  int16_t copy_id = -1;
  int16_t base_id = -1; //not in aoe/ror
  int16_t TelemetryID = -1;

  // Type 20+
  float speed = 0;

  unit::RGE_Master_Moving_Object Moving;

  unit::RGE_Master_Action_Object Action;

  unit::RGE_Master_Combat_Object Combat;

  unit::RGE_Master_Missile_Object Missile;

  unit::TRIBE_Master_Combat_Object Tribe_Combat;

  unit::TRIBE_Master_Building_Object Tribe_Building;

protected:
  virtual void serializeObject(void);
};

}

#endif // GENIE_UNIT_H
