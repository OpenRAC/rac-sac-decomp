s32 holo_disguise_texture[SIZE_holo_disguise_texture] = {0}; /* D_L01_0026BB80 */

/* Rings that appear when the disguise breaks. */
FLASH_EmitterConfig holo_disguise_rings[5] = {
#include "data_inc/D_L01_0026BB88.inc"
};

s32 holo_disguise_ring_system[1] = {
#include "data_inc/D_L01_0026BCF0.inc"
};

s32 holo_disguise_confetti_system[1] = {
#include "data_inc/D_L01_0026BCF4.inc"
};

/* Pieces that burst from a broken disguise. */
Confetti_EmitterConfig holo_disguise_confetti[1] = {
#include "data_inc/D_L01_0026BCF8.inc"
};

f32 holo_disguise_full_size[1] = {
#include "data_inc/D_L01_0026BD58.inc"
};

/* Current size while the disguise appears. */
f32 holo_disguise_size[1] = {0}; /* D_L01_0026BD5C */

char holo_disguise_class_name[16] = {
#include "data_inc/D_L01_002A7BD0.inc"
};

char holo_introduction_hint[24] = {
#include "data_inc/D_L01_002A7C48.inc"
};

u32 holo_disguise_confetti_colors[4] = {
#include "data_inc/D_L01_002AC220.inc"
};

/* Transparency and glow by kind of enemy. */
DisguiseLookTable disguise_looks[1] = {
#include "data_inc/D_L01_002AC230.inc"
};

u32 holo_disguise_sounds[2] = {
#include "data_inc/D_L01_002AC2B8.inc"
};

/* Joints that get no glow. */
u32 disguise_glow_excluded_joints[2] = {
#include "data_inc/D_L01_002AF098.inc"
};

MobyTypeInfo HoloDisguise_typeInfo[1] = {
#include "data_inc/HoloDisguise_typeInfo.inc"
};
