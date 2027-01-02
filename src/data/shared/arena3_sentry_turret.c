MobyTypeInfo Arena3SentryTurret_typeInfo[1] = {
#include "data_inc/Arena3SentryTurret_typeInfo.inc"
};

/* Whether the cut scene of the first missile was shown. */
u8 sentry_first_missile_scene_shown[1] = {0}; /* D_L14_00294A08 */

/* Whether the missiles start without the cut scene. */
u8 sentry_missile_scene_done[7] = {0}; /* D_L14_00294A09 */

char arena3_sentry_turret_class_name[24] = {
#include "data_inc/D_L14_002CFA28.inc"
};

/* Help after too many shots of the wrong kind. */
char sentry_turret_wrong_shot_text[24] = {
#include "data_inc/D_L14_002CFAA8.inc"
};

/* Jump table of a switch. */
u32 switch_arena3_sentry_turret_update[6] = {
#include "data_inc/D_L14_002CFAC0.inc"
};

char arena3_sentry_turret_pvars_name[24] = {
#include "data_inc/D_L14_002D3E38.inc"
};

/* Mouth of the barrel that shoots second, in the space of the turret. */
Vec4 sentry_turret_second_muzzle[1] = {
#include "data_inc/D_L14_002D3FC0.inc"
};

/* Mouth of the barrel that shoots first, in the space of the turret. */
Vec4 sentry_turret_first_muzzle[1] = {
#include "data_inc/D_L14_002D3FD0.inc"
};

ReticleParams sentry_turret_small_reticle[1] = {
#include "data_inc/D_L14_002D3FE0.inc"
};

ReticleParams sentry_turret_large_reticle[1] = {
#include "data_inc/D_L14_002D4000.inc"
};

u32 sentry_turret_sounds[6] = {
#include "data_inc/D_L14_002D4020.inc"
};
