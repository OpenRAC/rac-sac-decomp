u32 gb_midge_extra_content_size[1] = {0}; /* D_L20_00206AF0 */

s32 gbm_attack_energy_system[1] = {
#include "data_inc/D_L20_00206AF4.inc"
};

/* Electric arcs of the attack. */
Electric_Config gb_midge_attack_arcs[1] = {
#include "data_inc/D_L20_00206AF8.inc"
};

char gb_midge_class_name[8] = {
#include "data_inc/D_L20_0023CA00.inc"
};

char gb_midge_pvars_name[16] = {
#include "data_inc/D_L20_0023E1F8.inc"
};

/* Idle animations of a midge while it is being hacked. */
BasicIdleConfig gb_midge_hack_idle[1] = {
#include "data_inc/D_L20_0023E248.inc"
};

BasicIdleConfig gb_midge_idle[1] = {
#include "data_inc/D_L20_0023E258.inc"
};

/* What the target controller calls for a midge. */
TEntryVTableSlot gb_midge_target_callbacks[1] = {
#include "data_inc/D_L20_0023E268.inc"
};

/* What the collision controller calls for a midge. */
CollisionVTable gb_midge_collision_callbacks[1] = {
#include "data_inc/D_L20_0023E278.inc"
};

MobyTypeInfo GBMidge_typeInfo[1] = {
#include "data_inc/GBMidge_typeInfo.inc"
};
