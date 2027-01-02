MobyTypeInfo ClankPlr_typeInfo[1] = {
#include "data_inc/ClankPlr_typeInfo.inc"
};

/* Widgets of the quick select ring. */
QuickSelectLayout clank_quick_select_layout[1] = {
#include "data_inc/D_L01_002636D0.inc"
};

/* Particle system of the ripples under his feet. */
s32 clank_ripple_system[1] = {
#include "data_inc/D_L01_0026B32C.inc"
};

/* Memory of the state machine of his moves. */
s32 clank_move_states_size[1] = {0}; /* D_L01_0026B3C4 */

/* Memory of the state machine of his weapons. */
s32 clank_weapon_states_size[1] = {0}; /* D_L01_0026B3C8 */

/* Negative until the setup ran; nothing in the code changes it. */
s32 clank_setup_marker[1] = {
#include "data_inc/D_L01_0026B3CC.inc"
};

/* Particle system of the sparks when he is hit. */
s32 clank_spark_system[2] = {
#include "data_inc/D_L01_0026B3D0.inc"
};

/* Flames of his boots while he glides or attacks from the air. */
GENPAR_ClankRocketBootConfigSlot clank_glide_flame[1] = {
#include "data_inc/D_L01_0026B3D8.inc"
};

/* Flames of his boots during a double jump. */
GENPAR_ClankRocketBootConfigSlot clank_double_jump_flame[1] = {
#include "data_inc/D_L01_0026B428.inc"
};

/* Flames of his rocket kick. */
GENPAR_ClankRocketKickConfigSlot clank_kick_flame[1] = {
#include "data_inc/D_L01_0026B478.inc"
};

/* Flames of the upgraded kick. */
GENPAR_ClankRocketKickConfig clank_upgraded_kick_flame[1] = {
#include "data_inc/D_L01_0026B4C8.inc"
};

/* Function that gets the animation events of Clank first. */
CallbackAddress clank_special_animation_event_callback[1] = {0}; /* D_L01_0026B514 */

/* Player object inside the state of the character. */
DataAddress clank_player[1] = {0}; /* D_L01_0026B518 */

s32 clank_jet_dust_system[1] = {
#include "data_inc/D_L01_0026CC34.inc"
};

s32 clank_jet_alternate_dust_system[1] = {
#include "data_inc/D_L01_0026CC38.inc"
};

s32 clank_jet_smoke_system[1] = {
#include "data_inc/D_L01_0026CC3C.inc"
};

s32 clank_jet_flame_system[1] = {
#include "data_inc/D_L01_0026CC40.inc"
};

s32 clank_jet_alternate_flame_system[1] = {
#include "data_inc/D_L01_0026CC44.inc"
};

s32 clank_jet_kick_system[1] = {
#include "data_inc/D_L01_0026CC48.inc"
};

char clank_plr_class_name[16] = {
#include "data_inc/D_L01_002A6E48.inc"
};

char clank_form_name[8] = {
#include "data_inc/D_L01_002AA5D0.inc"
};

char clank_plr_pvars_name[16] = {
#include "data_inc/D_L01_002AABE8.inc"
};

PLR_VTABLE clank_player_callbacks[1] = {
#include "data_inc/D_L01_002AAC28.inc"
};

VectorSlot clank_damage_spark_offset[1] = {
#include "data_inc/D_L01_002AAC70.inc"
};

u32 clank_sounds[4] = {
#include "data_inc/D_L01_002AAC80.inc"
};

PLAYER_GROUND_MOVES clank_strafe_back_moves[2] = {
#include "data_inc/D_L01_002AAC90.inc"
};

WeaponIdleConfig clank_weapon_idle[1] = {
#include "data_inc/D_L01_002AACC8.inc"
};

WeaponPullOutConfig clank_weapon_pull_out[1] = {
#include "data_inc/D_L01_002AACD8.inc"
};

WeaponFireConfig clank_weapon_fire[1] = {
#include "data_inc/D_L01_002AACF0.inc"
};

WeaponIdleConfig clank_ammo_weapon_idle[1] = {
#include "data_inc/D_L01_002AAD10.inc"
};

/* Gadget that is held without an animation when it has no ammunition. */
WeaponNoAnimIfNoAmmoConfig clank_ammo_weapon_empty[1] = {
#include "data_inc/D_L01_002AAD20.inc"
};

WeaponPullOutConfig clank_ammo_weapon_pull_out[1] = {
#include "data_inc/D_L01_002AAD28.inc"
};

WeaponFireConfig clank_ammo_weapon_fire[1] = {
#include "data_inc/D_L01_002AAD40.inc"
};

WeaponCatchConfig clank_weapon_catch[1] = {
#include "data_inc/D_L01_002AAD60.inc"
};

WeaponIdleConfig clank_second_weapon_idle[1] = {
#include "data_inc/D_L01_002AAD70.inc"
};

WeaponPullOutConfig clank_second_weapon_pull_out[1] = {
#include "data_inc/D_L01_002AAD80.inc"
};

WeaponFireConfig clank_second_weapon_fire[1] = {
#include "data_inc/D_L01_002AAD98.inc"
};

WeaponFireStreamingConfig clank_second_weapon_stream[1] = {
#include "data_inc/D_L01_002AADB8.inc"
};

WeaponIdleConfig clank_sixth_weapon_idle[1] = {
#include "data_inc/D_L01_002AADD0.inc"
};

WeaponPullOutConfig clank_sixth_weapon_pull_out[1] = {
#include "data_inc/D_L01_002AADE0.inc"
};

WeaponFireStreaming3PartConfig clank_sixth_weapon_stream[1] = {
#include "data_inc/D_L01_002AADF8.inc"
};

WeaponIdleConfig clank_third_weapon_idle[1] = {
#include "data_inc/D_L01_002AAE18.inc"
};

WeaponPullOutConfig clank_third_weapon_pull_out[1] = {
#include "data_inc/D_L01_002AAE28.inc"
};

WeaponFireConfig clank_third_weapon_fire[1] = {
#include "data_inc/D_L01_002AAE40.inc"
};

WeaponPullOutConfig clank_seventh_weapon_pull_out[1] = {
#include "data_inc/D_L01_002AAE60.inc"
};

WeaponFireConfig clank_seventh_weapon_fire[1] = {
#include "data_inc/D_L01_002AAE78.inc"
};

WeaponIdleConfig clank_seventh_weapon_idle[1] = {
#include "data_inc/D_L01_002AAE98.inc"
};

WeaponPullOutConfig clank_fourth_weapon_pull_out[1] = {
#include "data_inc/D_L01_002AAEA8.inc"
};

WeaponIdleConfig clank_fourth_weapon_idle[1] = {
#include "data_inc/D_L01_002AAEC0.inc"
};

WeaponPullOutConfig clank_fifth_weapon_pull_out[1] = {
#include "data_inc/D_L01_002AAED0.inc"
};

WeaponFireConfig clank_fifth_weapon_fire[1] = {
#include "data_inc/D_L01_002AAEE8.inc"
};

WeaponIdleConfig clank_fifth_weapon_idle[1] = {
#include "data_inc/D_L01_002AAF08.inc"
};

WeaponAkimboPullOutConfig clank_knuckles_pull_out[1] = {
#include "data_inc/D_L01_002AAF18.inc"
};

WeaponAkimboIdleConfig clank_knuckles_idle[1] = {
#include "data_inc/D_L01_002AAF30.inc"
};

WeaponPunchConfig clank_knuckle_punch[1] = {
#include "data_inc/D_L01_002AAF48.inc"
};

WeaponPunchConfig clank_knuckle_combo_punch[1] = {
#include "data_inc/D_L01_002AAF60.inc"
};

LedgeGrabConfig clank_ledge_grab_config[1] = {
#include "data_inc/D_L01_002AAF78.inc"
};

PunchConfig clank_punch_config[1] = {
#include "data_inc/D_L01_002AAFD0.inc"
};

PunchConfig clank_combo_punch_config[1] = {
#include "data_inc/D_L01_002AB058.inc"
};

PunchConfig clank_second_combo_punch_config[1] = {
#include "data_inc/D_L01_002AB0E0.inc"
};

PunchConfig clank_super_kick_config[1] = {
#include "data_inc/D_L01_002AB168.inc"
};

TakeDownTable clank_take_down_settings[1] = {
#include "data_inc/D_L01_002AB1F0.inc"
};

SPARK_Config clank_damage_sparks[1] = {
#include "data_inc/D_L01_002AB2A8.inc"
};

SpriteFlatEmitParams clank_footstep_ripples[1] = {
#include "data_inc/D_L01_002AB2D0.inc"
};

SplashParams clank_footstep_splash[1] = {
#include "data_inc/D_L01_002AB318.inc"
};

SplashParams clank_wade_splash[1] = {
#include "data_inc/D_L01_002AB330.inc"
};

SpriteFlatEmitParams clank_wade_ripples[1] = {
#include "data_inc/D_L01_002AB348.inc"
};

ClankRocketConfig aerial_attack_rockets[1] = {
#include "data_inc/D_L01_002AB390.inc"
};

MobyFlameConfigSlot clank_bounce_flames[1] = {
#include "data_inc/D_L01_002AB410.inc"
};

TeleportConfig clank_port_teleport[1] = {
#include "data_inc/D_L01_002AB428.inc"
};

MobyShockedConfig clank_damage_shock[1] = {
#include "data_inc/D_L01_002AB438.inc"
};

PredictorConstraints clank_predictor_limits[1] = {
#include "data_inc/D_L01_002AB458.inc"
};

StrafeAnimations clank_jump_animations[1] = {
#include "data_inc/D_L01_002AB498.inc"
};

FistStreakConfig clank_punch_streak[1] = {
#include "data_inc/D_L01_002AB4D8.inc"
};

/* Side and height of the hands in each step of the attack. */
Vec2 aerial_attack_hand_steps[9] = {
#include "data_inc/D_L01_002AB4E0.inc"
};

DUST_Config clank_rocket_dust[1] = {
#include "data_inc/D_L01_002AE9A8.inc"
};

PunchConfig clank_knuckle_punch_config[1] = {
#include "data_inc/D_L01_002AED70.inc"
};

PunchConfig clank_knuckle_combo_punch_config[1] = {
#include "data_inc/D_L01_002AEDF8.inc"
};

DUST_Config foot_rocket_dust[1] = {
#include "data_inc/D_L01_002AEE80.inc"
};

SmokeConfig aerial_attack_rocket_smoke[1] = {
#include "data_inc/D_L01_002AEEB8.inc"
};

u32 D_L02_00211B04[1] = {0}; /* D_L02_00211B04 */

/* Shown when the vehicle is hit. */
char clank_vehicle_evade_hint[24] = {
#include "data_inc/D_L08_00224018.inc"
};

/* Now and then shown when the vehicle is hit. */
char clank_vehicle_get_hit_line[20] = {
#include "data_inc/D_L08_00224030.inc"
};

u32 G_ClankAutoTargetObjectPriority[2] = {
#include "data_inc/G_ClankAutoTargetObjectPriority.inc"
};

f32 G_ClankHeight[1] = {
#include "data_inc/G_ClankHeight.inc"
};

VirtualEntry _vt$10ClankDrown[13] = {
#include "data_inc/_vt$10ClankDrown.inc"
};

VirtualEntry _vt$10ClankPunch[13] = {
#include "data_inc/_vt$10ClankPunch.inc"
};

VirtualEntry _vt$11ClankBounce[13] = {
#include "data_inc/_vt$11ClankBounce.inc"
};

VirtualEntry _vt$11ClankLaunch[13] = {
#include "data_inc/_vt$11ClankLaunch.inc"
};

VirtualEntry _vt$12ClankVehicle[5] = {
#include "data_inc/_vt$12ClankVehicle.inc"
};

VirtualEntry _vt$14ClankSuperKick[13] = {
#include "data_inc/_vt$14ClankSuperKick.inc"
};

VirtualEntry _vt$15ClankComboPunch[13] = {
#include "data_inc/_vt$15ClankComboPunch.inc"
};

VirtualEntry _vt$15ClankStrafeBack[14] = {
#include "data_inc/_vt$15ClankStrafeBack.inc"
};

VirtualEntry _vt$17ClankAerialAttack[13] = {
#include "data_inc/_vt$17ClankAerialAttack.inc"
};

VirtualEntry _vt$18ClankSuperKickFall[13] = {
#include "data_inc/_vt$18ClankSuperKickFall.inc"
};

VirtualEntry _vt$9ClankJump[13] = {
#include "data_inc/_vt$9ClankJump.inc"
};

VirtualEntry _vt$9ClankPort[13] = {
#include "data_inc/_vt$9ClankPort.inc"
};

GadgetLevel g_ClankPDA0[1] = {
#include "data_inc/g_ClankPDA0.inc"
};

/* Speeds and animations of his wading. */
PLAYER_GROUND_MOVES g_clankWadeSpeeds[2] = {
#include "data_inc/g_clankWadeSpeeds.inc"
};

/* Speeds and animations of his movement on the ground. */
ClankGroundMoves g_clank_gnd_move_spds[1] = {
#include "data_inc/g_clank_gnd_move_spds.inc"
};

f32 g_clank_jump_gravity[1] = {
#include "data_inc/g_clank_jump_gravity.inc"
};

u32 g_pClankPlayer[1] = {0}; /* g_pClankPlayer */
