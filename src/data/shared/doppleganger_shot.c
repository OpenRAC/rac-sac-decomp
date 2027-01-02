s32 doppleganger_shot_ring_system[1] = {
#include "data_inc/D_L19_002776A8.inc"
};

u32 doppleganger_shot_ring_color[1] = {
#include "data_inc/D_L19_002776AC.inc"
};

s32 doppleganger_shot_ray_systems[2] = {
#include "data_inc/D_L19_002776B0.inc"
};

char doppleganger_shot_class_name[24] = {
#include "data_inc/D_L19_002B5698.inc"
};

/* Particle textures of the two light rays of a shot. */
s32 doppleganger_shot_ray_textures[2] = {
#include "data_inc/D_L19_002BA8E0.inc"
};

/* The two light rays of a shot. */
GodRay_Params doppleganger_shot_rays[2] = {
#include "data_inc/D_L19_002BA8E8.inc"
};

/* Particle textures of the two turning cards of a shot. */
s32 doppleganger_shot_card_textures[2] = {
#include "data_inc/D_L19_002BA920.inc"
};

u32 doppleganger_shot_card_colors[2] = {
#include "data_inc/D_L19_002BA928.inc"
};

/* Rings that a shot leaves behind. */
EngineRing_Config doppleganger_shot_rings[1] = {
#include "data_inc/D_L19_002BA930.inc"
};

/* The noise that enemies hear when a shot is fired. */
AudioEventParams doppleganger_shot_fire_noise[1] = {
#include "data_inc/D_L19_002BA958.inc"
};

/* The noise that enemies hear when a shot bursts. */
AudioEventParams doppleganger_shot_hit_noise[1] = {
#include "data_inc/D_L19_002BA970.inc"
};

u32 doppleganger_shot_sounds[2] = {
#include "data_inc/D_L19_002BA988.inc"
};

MobyTypeInfo DopplegangerShot_typeInfo[1] = {
#include "data_inc/DopplegangerShot_typeInfo.inc"
};
