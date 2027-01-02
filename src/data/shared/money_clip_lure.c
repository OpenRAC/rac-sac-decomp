u32 money_clip_beam_vertex_count[1] = {0}; /* D_L01_0026C5F8 */

/* Mesh of the beam above the money clip. */
DataAddress money_clip_beam_vertices[1] = {0}; /* D_L01_0026C5FC */

s32 money_clip_confetti_system[1] = {
#include "data_inc/D_L01_0026C600.inc"
};

u32 D_L01_0026C604[1] = {0}; /* D_L01_0026C604 */

u32 money_clip_confetti_colors[4] = {
#include "data_inc/D_L01_0026C608.inc"
};

Confetti_EmitterConfig money_clip_confetti[1] = {
#include "data_inc/D_L01_0026C618.inc"
};

s32 money_clip_flash_system[2] = {
#include "data_inc/D_L01_0026C678.inc"
};

/* Flash that shows when the clip lures an enemy. */
FLASH_EmitterConfig money_clip_catch_flash[1] = {
#include "data_inc/D_L01_0026C680.inc"
};

/* Particle system of the flashes stacked above the clip. */
s32 money_clip_ring_system[1] = {
#include "data_inc/D_L01_0026C6C8.inc"
};

s32 money_clip_spark_system[1] = {
#include "data_inc/D_L01_0026C6CC.inc"
};

STREAK_SphereEmitter money_clip_spark_emitter[1] = {
#include "data_inc/D_L01_0026C6D0.inc"
};

char money_clip_lure_class_name[16] = {
#include "data_inc/D_L01_002A8D20.inc"
};

Vec2 money_clip_beam_texture_scale[1] = {
#include "data_inc/D_L01_002AD3D8.inc"
};

AudioEventParams money_clip_lure_noise[1] = {
#include "data_inc/D_L01_002AD3E0.inc"
};

STREAK_ConfigSlot money_clip_spark_streaks[1] = {
#include "data_inc/D_L01_002AD3F8.inc"
};

/* From the place of the clip to the origin of its model. */
VectorSlot money_clip_lure_origin_offset[1] = {
#include "data_inc/D_L01_002AD428.inc"
};

u32 money_clip_lure_sounds[4] = {
#include "data_inc/D_L01_002AD438.inc"
};

GloveConfig G_moneyClipLureConfig[1] = {
#include "data_inc/G_moneyClipLureConfig.inc"
};

MobyTypeInfo MoneyClipLure_typeInfo[1] = {
#include "data_inc/MoneyClipLure_typeInfo.inc"
};
