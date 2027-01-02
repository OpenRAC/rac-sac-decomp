/* Muzzles of the laser of the giant ship, then the one of its beam. */
Vec3 gclaser_muzzles[4] = {0}; /* D_L24_002213D0 */

s32 gclaser_smoke_system[2] = {
#include "data_inc/D_L24_00221400.inc"
};

/* Smoke of the cooling laser. */
DUST_ConeEmitter gclaser_smoke_emitter[1] = {
#include "data_inc/D_L24_00221408.inc"
};

/* Smoke particles for each frame. */
f32 gclaser_smoke_rate[1] = {
#include "data_inc/D_L24_00221458.inc"
};

/* Particle system of the flares of the cooling laser. */
s32 gclaser_flare_system[1] = {
#include "data_inc/D_L24_0022145C.inc"
};

/* Flares of the cooling laser. */
DUST_ConeEmitter gclaser_flare_emitter[1] = {
#include "data_inc/D_L24_00221460.inc"
};

/* Flares for each frame. */
f32 gclaser_flare_rate[1] = {
#include "data_inc/D_L24_002214B0.inc"
};

/* Particle system of the charging and the firing laser. */
s32 gclaser_beam_particle_system[1] = {
#include "data_inc/D_L24_002214B4.inc"
};

/* Particles that gather at the muzzles. */
DUST_ConeEmitter gclaser_charge_emitter[1] = {
#include "data_inc/D_L24_002214B8.inc"
};

/* Charge particles for each frame. */
f32 gclaser_charge_rate[2] = {
#include "data_inc/D_L24_00221508.inc"
};

/* Particles at the muzzle and along the sweep. */
DUST_ConeEmitter gclaser_fire_emitter[1] = {0}; /* D_L24_00221510 */

/* Particles along the beam. */
DUST_ConeEmitter gclaser_beam_emitter[1] = {0}; /* D_L24_00221560 */

u32 gclaser_start_color[1] = {
#include "data_inc/D_L24_002215B0.inc"
};

u32 gclaser_end_color[1] = {
#include "data_inc/D_L24_002215B4.inc"
};

/* Particles per frame. */
f32 gclaser_muzzle_emit_rate[1] = {
#include "data_inc/D_L24_002215B8.inc"
};

/* Particles per frame. */
f32 gclaser_beam_emit_rate[1] = {
#include "data_inc/D_L24_002215BC.inc"
};

/* Particles per frame. */
f32 gclaser_sweep_emit_rate[1] = {
#include "data_inc/D_L24_002215C0.inc"
};

Cylinder_Config gclaser_inner_cylinder[1] = {
#include "data_inc/D_L24_002215C8.inc"
};

Cylinder_Config gclaser_outer_cylinder[1] = {
#include "data_inc/D_L24_002215F0.inc"
};

char gclaser_class_name[8] = {
#include "data_inc/D_L24_00259280.inc"
};

char gclaser_recharge_help_name[24] = {
#include "data_inc/D_L24_002592F0.inc"
};

char gclaser_weapons_help_name[24] = {
#include "data_inc/D_L24_00259308.inc"
};

char gclaser_pvars_name[16] = {
#include "data_inc/D_L24_0025A640.inc"
};

GCS_HitInfo gclaser_hit[1] = {
#include "data_inc/D_L24_0025A650.inc"
};

DUST_Config gclaser_cool_smoke[1] = {
#include "data_inc/D_L24_0025A658.inc"
};

DUST_Config gclaser_cool_flare[1] = {
#include "data_inc/D_L24_0025A690.inc"
};

DUST_Config gclaser_charge_dust[1] = {
#include "data_inc/D_L24_0025A6C8.inc"
};

/* At the far end of the beam while it grows. */
DUST_Config gclaser_beam_end_dust[1] = {
#include "data_inc/D_L24_0025A700.inc"
};

DUST_Config gclaser_sweep_dust[1] = {
#include "data_inc/D_L24_0025A738.inc"
};

DUST_Config gclaser_muzzle_dust[1] = {
#include "data_inc/D_L24_0025A770.inc"
};

DUST_Config gclaser_beam_dust[1] = {
#include "data_inc/D_L24_0025A7A8.inc"
};

MobyTypeInfo GCLASER_typeInfo[1] = {
#include "data_inc/GCLASER_typeInfo.inc"
};
