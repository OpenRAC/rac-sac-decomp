MobyAddress dam_lawnmower_moby[1] = {0}; /* D_L27_0020B744 */

s32 dam_lawnmower_smoke_system[1] = {
#include "data_inc/D_L27_0020B748.inc"
};

s32 dam_lawnmower_debris_system[1] = {
#include "data_inc/D_L27_0020B74C.inc"
};

s32 dam_lawnmower_pirate_smoke_system[1] = {
#include "data_inc/D_L27_0020B750.inc"
};

s32 dam_lawnmower_explosion_smoke_system[1] = {
#include "data_inc/D_L27_0020B754.inc"
};

f32 dam_lawnmower_model_scale[2] = {
#include "data_inc/D_L27_0020B758.inc"
};

GENPAR_UVColorRotVelGravConfigSlot dam_lawnmower_smoke[1] = {
#include "data_inc/D_L27_0020B760.inc"
};

DEBRIS_ConfigSlot dam_lawnmower_debris[1] = {
#include "data_inc/D_L27_0020B7B8.inc"
};

/* Takes the colors of the pirate that was hit. */
DEBRIS_ConfigSlot dam_lawnmower_pirate_debris[1] = {
#include "data_inc/D_L27_0020B7F0.inc"
};

GENPAR_UVColorRotVelGravConfigSlot dam_lawnmower_pirate_smoke[1] = {
#include "data_inc/D_L27_0020B828.inc"
};

GENPAR_UVColorRotVelGravConfigSlot dam_lawnmower_explosion_smoke[1] = {
#include "data_inc/D_L27_0020B880.inc"
};

char dam_lawnmower_class_name[16] = {
#include "data_inc/D_L27_00240F70.inc"
};

SpringParamsSlot dam_lawnmower_turn_spring[1] = {
#include "data_inc/D_L27_00242828.inc"
};

/* Place of the smoke on the mower. */
VectorSlot dam_lawnmower_smoke_offset[1] = {
#include "data_inc/D_L27_00242838.inc"
};

/* Place on the mower from which debris is thrown. */
VectorSlot dam_lawnmower_debris_offset[1] = {
#include "data_inc/D_L27_00242848.inc"
};

VectorSlot dam_lawnmower_seat_offset[1] = {
#include "data_inc/D_L27_00242858.inc"
};

/* Half of the width and of the length of the smoke. */
f32 dam_lawnmower_smoke_extents[2] = {
#include "data_inc/D_L27_00242868.inc"
};

/* Name hashes of the sounds. */
u32 dam_lawnmower_sounds[6] = {
#include "data_inc/D_L27_00242870.inc"
};

/* Start and end color of the debris. */
ColorPair dam_lawnmower_debris_colors[1] = {
#include "data_inc/D_L27_00242888.inc"
};

/* Start and end color of the debris by kind of pirate. */
ColorPair dam_lawnmower_pirate_debris_colors[4] = {
#include "data_inc/D_L27_00242890.inc"
};

MobyTypeInfo DamLawnmower_typeInfo[1] = {
#include "data_inc/DamLawnmower_typeInfo.inc"
};
