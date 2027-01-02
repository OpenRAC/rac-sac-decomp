u8 qwark_blaster_rapid_fire[SIZE_qwark_blaster_rapid_fire] = {0}; /* D_L11_0028557C */

/* Smoke rings behind a bolt. */
GENPAR_QwarkBlasterSmokeRingConfig qwark_blaster_smoke_ring[1] = {
#include "data_inc/D_L11_00285580.inc"
};

/* Smoke rings behind a bolt of the second kind. */
GENPAR_QwarkBlasterSmokeRingConfig qwark_blaster_second_smoke_ring[1] = {
#include "data_inc/D_L11_002855B0.inc"
};

GENPAR_SmokeTrailConfig qwark_launch_smoke[1] = {
#include "data_inc/D_L11_002855E0.inc"
};

GENPAR_SmokeTrailConfig qwark_launch_second_smoke[1] = {
#include "data_inc/D_L11_00285628.inc"
};

u32 qwark_player[1] = {0}; /* D_L11_00285678 */

/* Largest memory that a state of the state machine needs. */
s32 qwark_state_memory_size[1] = {0}; /* D_L11_0028567C */

/* Largest memory that a state of the state machine needs. */
s32 qwark_weapon_state_memory_size[1] = {0}; /* D_L11_00285680 */

s32 qwark_launch_smoke_system[1] = {
#include "data_inc/D_L11_00285684.inc"
};

s32 qwark_launch_smoke_trail_system[2] = {
#include "data_inc/D_L11_00285688.inc"
};

/* One of the lines at the death of Qwark. */
char qwark_death_line_1[16] = {
#include "data_inc/D_L11_002C2AB0.inc"
};

/* One of the lines at the death of Qwark. */
char qwark_death_line_2[16] = {
#include "data_inc/D_L11_002C2AC0.inc"
};

char qwark_player_moby_class_name[16] = {
#include "data_inc/D_L11_002C2AD0.inc"
};

VectorSlot qwark_blaster_muzzle_offset[1] = {
#include "data_inc/D_L11_002C6B98.inc"
};

/* Place of the eye in the first person view. */
VectorSlot qwark_blaster_view_offset[1] = {
#include "data_inc/D_L11_002C6BA8.inc"
};

f32 qwark_blaster_streak_settings[12] = {
#include "data_inc/D_L11_002C6BB8.inc"
};

PLAYER_AutoAimConfigSlot qwark_blaster_auto_aim[1] = {
#include "data_inc/D_L11_002C6BE8.inc"
};

/* Limits for the prediction of his movement. */
PredictorConstraints qwark_predictor_constraints[1] = {
#include "data_inc/D_L11_002C6C08.inc"
};

PLR_VTABLE qwark_player_callbacks[1] = {
#include "data_inc/D_L11_002C6C48.inc"
};

/* Places of the smoke on the left and on the right. */
Vec3 qwark_launch_smoke_offsets[2] = {
#include "data_inc/D_L11_002C6C90.inc"
};

/* Speeds and animations of the backward strafe. */
PLAYER_GROUND_MOVES qwark_strafe_back_moves[2] = {
#include "data_inc/D_L11_002C6CA8.inc"
};

PunchConfig qwark_first_punch[1] = {
#include "data_inc/D_L11_002C6CE0.inc"
};

PunchConfig qwark_second_punch[1] = {
#include "data_inc/D_L11_002C6D68.inc"
};

PunchConfig qwark_third_punch[1] = {
#include "data_inc/D_L11_002C6DF0.inc"
};

WeaponIdleConfig qwark_weapon_idle[1] = {
#include "data_inc/D_L11_002C6E78.inc"
};

WeaponFireConfig qwark_weapon_fire[1] = {
#include "data_inc/D_L11_002C6E88.inc"
};

WeaponIdleConfig qwark_vacuum_idle[1] = {
#include "data_inc/D_L11_002C6EA8.inc"
};

WeaponFireConfig qwark_vacuum_fire[1] = {
#include "data_inc/D_L11_002C6EB8.inc"
};

WeaponPullOutConfig qwark_vacuum_pull_out[1] = {
#include "data_inc/D_L11_002C6ED8.inc"
};

WeaponFireStreaming3PartConfig qwark_vacuum_suck[1] = {
#include "data_inc/D_L11_002C6EF0.inc"
};

u32 qwark_sounds[2] = {
#include "data_inc/D_L11_002C6F10.inc"
};

/* Axis of the turn of the upper body. */
VectorSlot qwark_strafe_turn_axis[1] = {
#include "data_inc/D_L11_002C6F18.inc"
};

MobyTypeInfo QwarkBlaster_typeInfo[1] = {
#include "data_inc/QwarkBlaster_typeInfo.inc"
};

MobyTypeInfo QwarkPlayerMoby_typeInfo[1] = {
#include "data_inc/QwarkPlayerMoby_typeInfo.inc"
};

VirtualEntry _vt$10QwarkDeath[13] = {
#include "data_inc/_vt$10QwarkDeath.inc"
};

VirtualEntry _vt$10QwarkPunch[13] = {
#include "data_inc/_vt$10QwarkPunch.inc"
};

VirtualEntry _vt$11QwarkGetHit[13] = {
#include "data_inc/_vt$11QwarkGetHit.inc"
};

VirtualEntry _vt$11QwarkLaunch[13] = {
#include "data_inc/_vt$11QwarkLaunch.inc"
};

VirtualEntry _vt$13QwarkPostJump[13] = {
#include "data_inc/_vt$13QwarkPostJump.inc"
};

VirtualEntry _vt$15QwarkStrafeBack[14] = {
#include "data_inc/_vt$15QwarkStrafeBack.inc"
};

VirtualEntry _vt$16QwarkFallToDeath[13] = {
#include "data_inc/_vt$16QwarkFallToDeath.inc"
};

VirtualEntry _vt$19QwarkMovingOnGround[13] = {
#include "data_inc/_vt$19QwarkMovingOnGround.inc"
};

VirtualEntry _vt$21QwarkRemoteControlled[13] = {
#include "data_inc/_vt$21QwarkRemoteControlled.inc"
};

VirtualEntry _vt$9QwarkFall[13] = {
#include "data_inc/_vt$9QwarkFall.inc"
};

VirtualEntry _vt$9QwarkIdle[13] = {
#include "data_inc/_vt$9QwarkIdle.inc"
};

VirtualEntry _vt$9QwarkJump[13] = {
#include "data_inc/_vt$9QwarkJump.inc"
};

GadgetLevel g_QwarkBlasterDef0[1] = {
#include "data_inc/g_QwarkBlasterDef0.inc"
};

f32 g_Qwark_HP[2] = {
#include "data_inc/g_Qwark_HP.inc"
};

PLAYER_GROUND_MOVES g_qwark_gnd_move_spds[3] = {
#include "data_inc/g_qwark_gnd_move_spds.inc"
};

f32 g_qwark_jump_gravity[2] = {
#include "data_inc/g_qwark_jump_gravity.inc"
};
