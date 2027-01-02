MobyAddress zilla_bot_instance[1] = {0}; /* D_L05_00203554 */

s32 zilla_bot_spark_system[1] = {
#include "data_inc/D_L05_00203558.inc"
};

/* Particle system of the energy that gathers before the beam. */
s32 zilla_bot_charge_system[1] = {
#include "data_inc/D_L05_0020355C.inc"
};

/* Set by the transition, so that a later start skips the first phase. */
u8 zilla_bot_starts_at_phase_two[4] = {0}; /* D_L05_00203560 */

/* Particles that the bones give off. */
s32 zilla_bot_bone_particle_system[1] = {
#include "data_inc/D_L05_00203564.inc"
};

/* Step of the relocation in a frame. */
f32 zilla_bot_relocate_rate[1] = {
#include "data_inc/D_L05_00203568.inc"
};

/* Seconds of a relocation before the difficulty is added. */
f32 zilla_bot_relocate_time[1] = {
#include "data_inc/D_L05_0020356C.inc"
};

/* Reticle under the player. */
ReticleParams zilla_bot_reticle[1] = {
#include "data_inc/D_L05_00203570.inc"
};

Electric_ConfigSlot zilla_bot_electric_config[1] = {
#include "data_inc/D_L05_00203590.inc"
};

GENPAR_UVColorRotVelGravConfig zilla_bot_bone_particle_config[1] = {
#include "data_inc/D_L05_002035D8.inc"
};

/* Whether strafing was on before the transition turned it off. */
u8 zilla_bot_strafe_saved[4] = {0}; /* D_L05_0020362C */

char zilla_bot_mega_blaster_help_text[32] = {
#include "data_inc/D_L05_00237970.inc"
};

char zilla_bot_blaster_help_text[32] = {
#include "data_inc/D_L05_00237990.inc"
};

/* Jump table of a switch. */
u32 switch_zilla_bot_update[16] = {
#include "data_inc/D_L05_002379B0.inc"
};

char zilla_bot_pvars_name[16] = {
#include "data_inc/D_L05_00238760.inc"
};

/* Height of the ground at each place of the fight. */
f32 zilla_bot_ground_heights[2] = {
#include "data_inc/D_L05_00238E38.inc"
};

SpringParamsSlot zilla_bot_turn_spring[1] = {
#include "data_inc/D_L05_00238E40.inc"
};

VectorSlot zilla_bot_camera_offset[1] = {
#include "data_inc/D_L05_00238E50.inc"
};

/* Places on the robot from which the missiles start. */
Vec3 zilla_bot_missile_offsets[6] = {
#include "data_inc/D_L05_00238E60.inc"
};

/* Animation times at which the missiles start. */
f32 zilla_bot_missile_times[4] = {
#include "data_inc/D_L05_00238EA8.inc"
};

/* Angle between the two missiles of each launch. */
f32 zilla_bot_missile_spreads[4] = {
#include "data_inc/D_L05_00238EB8.inc"
};

VectorSlot zilla_bot_home_position[1] = {
#include "data_inc/D_L05_00238EC8.inc"
};

VectorSlot zilla_bot_phase_two_camera_position[1] = {
#include "data_inc/D_L05_00238ED8.inc"
};

/* Point of the ground around which the beam strikes. */
HorizontalOffset zilla_bot_mega_beam_center[1] = {
#include "data_inc/D_L05_00238EE8.inc"
};

/* Place on the robot from which the beam starts. */
VectorSlot zilla_bot_mega_beam_offset[1] = {
#include "data_inc/D_L05_00238EF0.inc"
};

/* Place on the robot where the energy gathers. */
VectorSlot zilla_bot_charge_offset[1] = {
#include "data_inc/D_L05_00238F00.inc"
};

/* Place beside a building to which the robot goes. */
HorizontalOffset zilla_bot_building_offset[1] = {
#include "data_inc/D_L05_00238F10.inc"
};

/* Place at which the robot enters the fight. */
VectorSlot zilla_bot_entry_position[1] = {
#include "data_inc/D_L05_00238F18.inc"
};

/* Signatures of the sounds of the robot. */
u32 zilla_bot_sounds[6] = {
#include "data_inc/D_L05_00238F28.inc"
};

SPARK_Config zilla_bot_transition_spark_config[1] = {
#include "data_inc/D_L05_00238F40.inc"
};

EnergyChargeConfig zilla_bot_charge_config[1] = {
#include "data_inc/D_L05_00238F68.inc"
};

EnergyEmitterConfig zilla_bot_charge_emitter_config[1] = {
#include "data_inc/D_L05_00238F98.inc"
};

char zilla_bot_help_text_0[24] = {
#include "data_inc/D_L05_00238FB0.inc"
};

char zilla_bot_help_text_1[32] = {
#include "data_inc/D_L05_00238FC8.inc"
};

char zilla_bot_help_text_2[32] = {
#include "data_inc/D_L05_00238FE8.inc"
};

char zilla_bot_help_text_3[32] = {
#include "data_inc/D_L05_00239008.inc"
};

char zilla_bot_help_text_4[24] = {
#include "data_inc/D_L05_00239028.inc"
};

char zilla_bot_help_text_5[24] = {
#include "data_inc/D_L05_00239040.inc"
};

HelpMessage zilla_bot_help_messages[6] = {
#include "data_inc/D_L05_00239058.inc"
};

SPARK_Config zilla_bot_bone_spark_config[1] = {
#include "data_inc/D_L05_002390B8.inc"
};

/* Bones that give sparks and the animation time from which they do. */
BoneTime zilla_bot_bone_spark_times[9] = {
#include "data_inc/D_L05_002390E0.inc"
};

MobyTypeInfo ZillaBot_typeInfo[1] = {
#include "data_inc/ZillaBot_typeInfo.inc"
};
