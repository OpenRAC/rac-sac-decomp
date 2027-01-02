/* Particle system of the sparks of a hit. */
s32 holo_knuckles_spark_system[1] = {
#include "data_inc/D_L01_0026BD60.inc"
};

char holo_knuckle_defend_hint[24] = {
#include "data_inc/D_L01_002A7D68.inc"
};

ClankPunchAnimConfig holo_knuckles_punch[1] = {
#include "data_inc/D_L01_002AC2D8.inc"
};

STREAK_ConfigSlot holo_knuckles_hit_streaks[1] = {
#include "data_inc/D_L01_002AC2F0.inc"
};

/* Size of the hand by hologram. */
Vec3 holo_knuckles_hand_sizes[8] = {
#include "data_inc/D_L01_002AC320.inc"
};

/* Holograms to choose from, by gadget level. */
HologramChances holo_knuckles_chances[8] = {
#include "data_inc/D_L01_002AC380.inc"
};

/* Where its shots and its aim start. */
VectorSlot holo_knuckles_muzzle_offset[1] = {0}; /* D_L01_002AC3C0 */

/* Place of the gadget in the first person view. */
VectorSlot holo_knuckles_first_person_offset[1] = {
#include "data_inc/D_L01_002AC3D0.inc"
};

/* What enemies hear when a hologram starts. */
AudioEventParams holo_knuckles_start_noise[1] = {
#include "data_inc/D_L01_002AC3E0.inc"
};

/* What enemies hear of a hit. */
AudioEventParams holo_knuckles_hit_noise[1] = {
#include "data_inc/D_L01_002AC3F8.inc"
};

u32 holo_knuckles_sounds[4] = {
#include "data_inc/D_L01_002AC410.inc"
};

HologramChance holo_knuckles_chances_0[3] = {
#include "data_inc/D_L01_002AF0A0.inc"
};

HologramChance holo_knuckles_chances_1[5] = {
#include "data_inc/D_L01_002AF0B8.inc"
};

HologramChance holo_knuckles_chances_2[6] = {
#include "data_inc/D_L01_002AF0E0.inc"
};

/* Chances of this level and of all higher ones. */
HologramChance holo_knuckles_chances_3[6] = {
#include "data_inc/D_L01_002AF110.inc"
};

MobyTypeInfo HoloKnuckles_typeInfo[1] = {
#include "data_inc/HoloKnuckles_typeInfo.inc"
};
