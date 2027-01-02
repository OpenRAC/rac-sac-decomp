/* Particle system of the falling snow. */
s32 snow_system[1] = {
#include "data_inc/D_L08_001F08C0.inc"
};

s32 snow_trail_ribbon_system[1] = {
#include "data_inc/D_L08_001F08C4.inc"
};

s32 snowboard_spray_system[1] = {
#include "data_inc/D_L08_001F08C8.inc"
};

s32 snowboard_clump_system[1] = {
#include "data_inc/D_L08_001F08CC.inc"
};

/* Part of a flake left over from the last frame. */
f32 snow_emission_remainder[2] = {0}; /* D_L08_001F08D0 */

/* Life, size and motion of the falling snow. */
GENPAR_SnowConfig snow_config[1] = {
#include "data_inc/D_L08_001F08D8.inc"
};
