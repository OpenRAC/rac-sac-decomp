s32 jack_missile_flash_system[1] = {
#include "data_inc/D_L11_00284E4C.inc"
};

s32 jack_missile_smoke_system[1] = {
#include "data_inc/D_L11_00284E98.inc"
};

f32 jack_missile_damage[1] = {
#include "data_inc/D_L11_00284E9C.inc"
};

/* Jack, in whose arena the missiles land. */
MobyAddress jack_missile_boss[1] = {0}; /* D_L11_00284EA0 */

char jack_missile_class_name[16] = {
#include "data_inc/D_L11_002C1988.inc"
};

/* Cone of smoke at the launch. */
SmokeConfig jack_missile_smoke[1] = {
#include "data_inc/D_L11_002C5B10.inc"
};

/* Name hashes of the sounds. */
u32 jack_missile_sounds[4] = {
#include "data_inc/D_L11_002C5B50.inc"
};

ShockwaveParams jack_missile_shockwave[1] = {
#include "data_inc/D_L11_002C5B60.inc"
};

MobyTypeInfo JackMissile_typeInfo[1] = {
#include "data_inc/JackMissile_typeInfo.inc"
};
