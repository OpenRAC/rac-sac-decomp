u8 bolt_spews_enabled[4] = {
#include "data_inc/D_L01_0026B284.inc"
};

/* Physics of the bolts that fall. */
BALLPHYSICS_ConfigSlot bolt_physics[1] = {
#include "data_inc/D_L01_0026B288.inc"
};

/* Particles that shine on a bolt at rest. */
GENPAR_BoltShineConfig bolt_shine_config[1] = {
#include "data_inc/D_L01_0026B2E0.inc"
};

/* Particles behind a bolt that flies to the player. */
GENPAR_BoltTrailConfig bolt_trail_config[1] = {
#include "data_inc/D_L01_0026B2F0.inc"
};

/* Bolt whose ground is checked in this update. */
u32 bolt_check_index[1] = {0}; /* D_L01_0026B324 */

/* Vector with which a bolt starts to roll. */
VectorSlot bolt_release_motion[1] = {
#include "data_inc/D_L01_002AAA88.inc"
};

u32 bolt_geometry_ids[4] = {
#include "data_inc/D_L01_002AAA98.inc"
};

BoltForms bolt_forms[1] = {
#include "data_inc/D_L01_002AAAA8.inc"
};

ACTOR_Type bolt_actor_type[1] = {
#include "data_inc/D_L01_002AAB88.inc"
};

u32 D_L03_002952FC[1] = {0}; /* D_L03_002952FC */
