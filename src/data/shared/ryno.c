s32 ryno_rocket_smoke_system[2] = {
#include "data_inc/D_L03_002960A8.inc"
};

char ryno_rocket_class_name[16] = {
#include "data_inc/D_L03_002D2CF0.inc"
};

/* Turned by the matrix of a rocket into its flight direction. */
VectorSlot rocket_forward_axis[1] = {
#include "data_inc/D_L03_002D2D68.inc"
};

/* The barrels of both forms. */
RynoShotPattern ryno_shot_patterns[2] = {
#include "data_inc/D_L03_002D7FC0.inc"
};

/* The colors of the three sparks of the muzzle flash. */
u32 ryno_flash_colors[4] = {
#include "data_inc/D_L03_002D8068.inc"
};

VectorSlot ryno_muzzle_offset[1] = {
#include "data_inc/D_L03_002D8078.inc"
};

/* Rockets in one shot for both forms. */
u32 ryno_shot_counts[2] = {
#include "data_inc/D_L03_002D8088.inc"
};

VectorSlot ryno_first_person_offset[1] = {
#include "data_inc/D_L03_002D8090.inc"
};

/* The push to the camera at a shot for both forms. */
f32 ryno_camera_kicks[2] = {
#include "data_inc/D_L03_002D80A0.inc"
};

/* The ranges of the aim help. */
PLAYER_AutoAimConfigSlot ryno_auto_aim[1] = {
#include "data_inc/D_L03_002D80A8.inc"
};

/* Name hashes of the sounds. */
u32 ryno_rocket_sounds[2] = {
#include "data_inc/D_L03_002D80C8.inc"
};

/* The largest turn in a frame. */
f32 ryno_rocket_turn_limits[4] = {
#include "data_inc/D_L03_002D80D0.inc"
};

SmokeConfig ryno_rocket_exhaust_smoke[1] = {
#include "data_inc/D_L03_002D80E0.inc"
};

MobyTypeInfo RynoRocket_typeInfo[1] = {
#include "data_inc/RynoRocket_typeInfo.inc"
};

MobyTypeInfo Ryno_typeInfo[1] = {
#include "data_inc/Ryno_typeInfo.inc"
};

GadgetLevel g_RYNODef0[1] = {
#include "data_inc/g_RYNODef0.inc"
};

GadgetLevel g_RYNODef1[1] = {
#include "data_inc/g_RYNODef1.inc"
};

GadgetLevel g_RYNODef2[1] = {
#include "data_inc/g_RYNODef2.inc"
};

GadgetLevel g_RYNODef3[1] = {
#include "data_inc/g_RYNODef3.inc"
};
