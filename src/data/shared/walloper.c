s32 walloper_wisp_system[2] = {
#include "data_inc/D_L03_002966B8.inc"
};

WalloperWisp_EmitterConfigSlot walloper_wisp[1] = {
#include "data_inc/D_L03_002966C0.inc"
};

WalloperWisp_EmitterConfigSlot walloper_upgraded_wisp[1] = {
#include "data_inc/D_L03_002966F8.inc"
};

MobyShockedConfig walloper_shock[1] = {
#include "data_inc/D_L03_00296730.inc"
};

s32 walloper_dust_system[2] = {
#include "data_inc/D_L03_00296750.inc"
};

DUST_SphereEmitter walloper_dust_emitters[2] = {
#include "data_inc/D_L03_00296758.inc"
};

s32 walloper_spark_system[2] = {
#include "data_inc/D_L03_00296798.inc"
};

DUST_SphereEmitter walloper_spark_emitters[2] = {
#include "data_inc/D_L03_002967A0.inc"
};

s32 walloper_burn_smoke_system[1] = {
#include "data_inc/D_L03_002976FC.inc"
};

DUST_SphereEmitter walloper_burn_smoke_emitter[1] = {
#include "data_inc/D_L03_00297700.inc"
};

s32 walloper_burn_fire_system[2] = {
#include "data_inc/D_L03_00297720.inc"
};

DUST_SphereEmitter walloper_burn_fire_emitter[1] = {
#include "data_inc/D_L03_00297728.inc"
};

char walloper_intro_help[24] = {
#include "data_inc/D_L03_002D3450.inc"
};

char walloper_speed_help[24] = {
#include "data_inc/D_L03_002D3468.inc"
};

char walloper_static_wave_help[24] = {
#include "data_inc/D_L03_002D3480.inc"
};

u32 D_L03_002D3498[2] = {0}; /* D_L03_002D3498 */

/* Jump table of a switch. */
u32 switch_walloper_post_anim_cb[6] = {
#include "data_inc/D_L03_002D34A0.inc"
};

/* The center of the blow on the bone of the glove. */
VectorSlot walloper_center_offset[1] = {
#include "data_inc/D_L03_002D8528.inc"
};

/* The full size of the sphere by weapon level. */
f32 walloper_sphere_radii[8] = {
#include "data_inc/D_L03_002D8538.inc"
};

/* How far it shocks enemies, by weapon level. */
f32 walloper_shock_radii[8] = {
#include "data_inc/D_L03_002D8558.inc"
};

Vec2 walloper_sphere_texture_scale[1] = {
#include "data_inc/D_L03_002D8578.inc"
};

ShockwaveParams walloper_shockwave[1] = {
#include "data_inc/D_L03_002D8580.inc"
};

/* Frames that a burnt body smokes. */
s32 walloper_burn_duration[2] = {
#include "data_inc/D_L03_002D85B8.inc"
};

DUST_Config walloper_dust_0[1] = {
#include "data_inc/D_L03_002D85C0.inc"
};

DUST_Config walloper_dust_1[1] = {
#include "data_inc/D_L03_002D85F8.inc"
};

DUST_Config walloper_spark_0[1] = {
#include "data_inc/D_L03_002D8630.inc"
};

DUST_Config walloper_spark_1[1] = {
#include "data_inc/D_L03_002D8668.inc"
};

/* Name hashes of the sounds. */
u32 walloper_sounds[2] = {
#include "data_inc/D_L03_002D86A0.inc"
};

DUST_Config walloper_burn_smoke_dust[1] = {
#include "data_inc/D_L03_002D8F88.inc"
};

DUST_Config walloper_burn_fire_dust[1] = {
#include "data_inc/D_L03_002D8FC0.inc"
};

ACTOR_Type walloper_burn_actor_type[1] = {
#include "data_inc/D_L03_002DA0E0.inc"
};

MobyTypeInfo Walloper_typeInfo[1] = {
#include "data_inc/Walloper_typeInfo.inc"
};

VirtualEntry _vt$12WalloperBurn[6] = {
#include "data_inc/_vt$12WalloperBurn.inc"
};

VirtualEntry _vt$16WalloperBurnType[7] = {
#include "data_inc/_vt$16WalloperBurnType.inc"
};

GadgetLevel g_WalloperDef0[1] = {
#include "data_inc/g_WalloperDef0.inc"
};

GadgetLevel g_WalloperDef1[1] = {
#include "data_inc/g_WalloperDef1.inc"
};

GadgetLevel g_WalloperDef2[1] = {
#include "data_inc/g_WalloperDef2.inc"
};

GadgetLevel g_WalloperDef3[1] = {
#include "data_inc/g_WalloperDef3.inc"
};

GadgetLevel g_WalloperDef4[1] = {
#include "data_inc/g_WalloperDef4.inc"
};

GadgetLevel g_WalloperDef5[1] = {
#include "data_inc/g_WalloperDef5.inc"
};

GadgetLevel g_WalloperDef6[1] = {
#include "data_inc/g_WalloperDef6.inc"
};

GadgetLevel g_WalloperDef7[1] = {
#include "data_inc/g_WalloperDef7.inc"
};

GadgetMod g_WalloperModAerial[1] = {
#include "data_inc/g_WalloperModAerial.inc"
};

GadgetMod g_WalloperModFaster[1] = {
#include "data_inc/g_WalloperModFaster.inc"
};
