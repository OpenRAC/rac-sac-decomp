/* Sine of the angle by which the swing of the wings turns in a frame. */
f32 opera_mothra_flap_sine[1] = {0}; /* D_L18_00214438 */

/* Cosine of the angle by which the swing of the wings turns in a frame. */
f32 opera_mothra_flap_cosine[1] = {0}; /* D_L18_0021443C */

s32 opera_mothra_charge_system[1] = {
#include "data_inc/D_L18_00214440.inc"
};

s32 opera_mothra_laser_system[1] = {
#include "data_inc/D_L18_00214444.inc"
};

s32 opera_mothra_smoke_system[1] = {
#include "data_inc/D_L18_00214448.inc"
};

s32 opera_mothra_sparkle_system[1] = {
#include "data_inc/D_L18_0021444C.inc"
};

/* Butterflies that died since the last call of the moth. */
f32 opera_mothra_dead_butterflies[1] = {0}; /* D_L18_00214450 */

/* Address of the moth while it is there. */
MobyAddress opera_mothra_moby[1] = {0}; /* D_L18_00214454 */

f32 opera_mothra_string_width[1] = {
#include "data_inc/D_L18_00214458.inc"
};

char opera_mothra_pvars_name[24] = {
#include "data_inc/D_L18_0024BF30.inc"
};

/* Strings that hold the body and the wings of the puppet. */
MothraString opera_mothra_strings[6] = {
#include "data_inc/D_L18_0024CE88.inc"
};

VectorSlot opera_mothra_laser_offset[1] = {
#include "data_inc/D_L18_0024CEE8.inc"
};

/* Least and greatest distance of the sparkles from the moth. */
f32 opera_mothra_sparkle_radius[2] = {0}; /* D_L18_0024CEF8 */

u32 opera_mothra_sounds[8] = {
#include "data_inc/D_L18_0024CF00.inc"
};

/* Where each shot goes, seen from the moving player. */
MothraShootOffset opera_mothra_shoot_offsets[7] = {
#include "data_inc/D_L18_0024CF20.inc"
};

EnergyChargeConfig opera_mothra_charge[1] = {
#include "data_inc/D_L18_0024CF58.inc"
};

EnergyEmitterConfig opera_mothra_charge_emitter[1] = {
#include "data_inc/D_L18_0024CF88.inc"
};

Line_Params opera_mothra_mine_laser_lines[2] = {
#include "data_inc/D_L18_0024CFA0.inc"
};

Line_Params opera_mothra_sweep_laser_lines[2] = {
#include "data_inc/D_L18_0024CFC8.inc"
};

FireSmokeConfig opera_mothra_explosion_smoke[1] = {
#include "data_inc/D_L18_0024CFF0.inc"
};

FireSmokeMotionSlot opera_mothra_explosion_smoke_motion[1] = {
#include "data_inc/D_L18_0024D028.inc"
};

SparkleConfig opera_mothra_explosion_sparkles[1] = {
#include "data_inc/D_L18_0024D048.inc"
};

SecurityLaserEndBurstConfig opera_mothra_laser_burst[1] = {
#include "data_inc/D_L18_0024D078.inc"
};

MobyTypeInfo OperaMothra_typeInfo[1] = {
#include "data_inc/OperaMothra_typeInfo.inc"
};
