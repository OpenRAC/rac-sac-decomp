/* Particle systems of the dripping fire and its smoke. */
DRIPPYFIRE_ID flamethrower_pen_fire_systems[1] = {
#include "data_inc/D_L01_0026B778.inc"
};

/* Particle system of the flames. */
s32 flamethrower_pen_flame_system[1] = {
#include "data_inc/D_L01_0026B780.inc"
};

/* Particle system of the smoke and sparks. */
s32 flamethrower_pen_smoke_system[1] = {
#include "data_inc/D_L01_0026B784.inc"
};

/* Decal system of the scorch marks. */
s32 flamethrower_pen_scorch_system[1] = {
#include "data_inc/D_L01_0026B7AC.inc"
};

DECAL_RampKey flamethrower_pen_scorch_keys[4] = {
#include "data_inc/D_L01_0026B7B0.inc"
};

DECAL_CSRampConfig flamethrower_pen_scorch_config[1] = {
#include "data_inc/D_L01_0026B840.inc"
};

DECAL_CircleVolume flamethrower_pen_scorch_circle[1] = {0}; /* D_L01_0026B860 */

/* Emitter along the joints of the flame. */
DUST_SphereEmitter flameEmitter[1] = {0}; /* flameEmitter */

DRIPPYFIRE_Config g_Flame_DrippyFireConfig[1] = {
#include "data_inc/g_Flame_DrippyFireConfig.inc"
};

/* Drops that fall from a burning object. */
DRIPPYFIRE_ConeEmitter g_Flame_DrippyFireEmitter[1] = {
#include "data_inc/g_Flame_DrippyFireEmitter.inc"
};
