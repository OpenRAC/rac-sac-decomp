Electric_ConfigSlot shock_bolt_random_arc[1] = {
#include "data_inc/D_L03_002954D8.inc"
};

Electric_Config shock_bolt_target_arc[1] = {
#include "data_inc/D_L03_00295520.inc"
};

u8 shock_bolts_initialized[2] = {0}; /* D_L03_00295564 */

u16 shock_bolt_last_handle[1] = {0}; /* D_L03_00295566 */

s32 shock_rocket_ground_flash_system[1] = {
#include "data_inc/D_L03_00296654.inc"
};

FLASH_EmitterConfig shock_rocket_ground_flash[1] = {
#include "data_inc/D_L03_00296658.inc"
};

DataAddress shock_wave_cylinder_vertices[1] = {0}; /* D_L03_0029697C */

char shock_rocket_shot_ground_fx_class_name[24] = {
#include "data_inc/D_L03_002D30E8.inc"
};

/* The up direction of a bolt. */
VectorSlot shock_bolt_up_vector[1] = {
#include "data_inc/D_L03_002D6EF0.inc"
};

char shock_rocket_shot_ground_fx_pvars_name[32] = {
#include "data_inc/D_L03_002D8418.inc"
};

/* Name hashes of the sounds. */
u32 shock_rocket_ground_effect_sounds[2] = {
#include "data_inc/D_L03_002D84F8.inc"
};

/* The root of a lightning tree along the axes of the effect. */
VectorSlot shock_rocket_ground_effect_tree_offset[1] = {
#include "data_inc/D_L03_002D8500.inc"
};

ACTOR_Type shock_wave_actor_type[1] = {
#include "data_inc/D_L03_002D8A78.inc"
};

MobyTypeInfo ShockRocketShotGroundFX_typeInfo[1] = {
#include "data_inc/ShockRocketShotGroundFX_typeInfo.inc"
};

VirtualEntry _vt$22ShockRocketShotContent[4] = {
#include "data_inc/_vt$22ShockRocketShotContent.inc"
};

GadgetLevel g_ShockRocketDef0[1] = {
#include "data_inc/g_ShockRocketDef0.inc"
};

GadgetLevel g_ShockRocketDef1[1] = {
#include "data_inc/g_ShockRocketDef1.inc"
};

GadgetLevel g_ShockRocketDef2[1] = {
#include "data_inc/g_ShockRocketDef2.inc"
};

GadgetLevel g_ShockRocketDef3[1] = {
#include "data_inc/g_ShockRocketDef3.inc"
};

GadgetLevel g_ShockRocketDef4[1] = {
#include "data_inc/g_ShockRocketDef4.inc"
};

GadgetLevel g_ShockRocketDef5[1] = {
#include "data_inc/g_ShockRocketDef5.inc"
};

GadgetLevel g_ShockRocketDef6[1] = {
#include "data_inc/g_ShockRocketDef6.inc"
};

GadgetLevel g_ShockRocketDef7[1] = {
#include "data_inc/g_ShockRocketDef7.inc"
};

GadgetMod g_ShockRocketModStaticCharge[1] = {
#include "data_inc/g_ShockRocketModStaticCharge.inc"
};

GadgetMod g_ShockRocketModTaser[1] = {
#include "data_inc/g_ShockRocketModTaser.inc"
};
