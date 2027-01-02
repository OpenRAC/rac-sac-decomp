/* Largest memory that a state of the state machine needs. */
s32 expat_guard_state_memory_size[1] = {0}; /* D_L10_0026D5B0 */

/* Times a guard must leave the take-down step before the hint may show again. */
s32 expat_guard_takedown_hint_delay[1] = {0}; /* D_L10_0026D5B4 */

char expat_guard_class_name[16] = {
#include "data_inc/D_L10_002A9E10.inc"
};

char expat_guard_hide_hint[16] = {
#include "data_inc/D_L10_002A9E88.inc"
};

char expat_guard_hide_line[16] = {
#include "data_inc/D_L10_002A9E98.inc"
};

char expat_guard_spotted_hint[24] = {
#include "data_inc/D_L10_002A9EA8.inc"
};

char expat_guard_spotted_line[16] = {
#include "data_inc/D_L10_002A9EC0.inc"
};

char expat_guard_pvars_name[16] = {
#include "data_inc/D_L10_002ADF78.inc"
};

/* Forward speed by the strength of the hit. */
f32 expat_guard_knockback_speeds[4] = {
#include "data_inc/D_L10_002ADFA8.inc"
};

/* Upward speed by the strength of the hit. */
f32 expat_guard_knockback_lifts[4] = {
#include "data_inc/D_L10_002ADFB8.inc"
};

/* Animation in a vine trap. */
TangleVineTrapConfig expat_guard_vine_trap[1] = {0}; /* D_L10_002ADFC8 */

HypnotizedConfig expat_guard_hypnotized[1] = {
#include "data_inc/D_L10_002AE000.inc"
};

/* How a guard that is not with the kingpin sees and hears. */
Alert_Config expat_guard_alone_alert[1] = {
#include "data_inc/D_L10_002AE018.inc"
};

/* How a guard of the kingpin sees and hears. */
Alert_Config expat_guard_escort_alert[1] = {
#include "data_inc/D_L10_002AE048.inc"
};

KnucklesKnockbackConfig expat_guard_knuckles_knockback[1] = {
#include "data_inc/D_L10_002AE078.inc"
};

RewardInfo expat_guard_reward_info[1] = {
#include "data_inc/D_L10_002AE0B0.inc"
};

/* Speed by the strength of the hit. */
f32 expat_guard_knuckles_knockback_speeds[4] = {
#include "data_inc/D_L10_002B10F0.inc"
};

/* Upward speed by the strength of the hit. */
f32 expat_guard_knuckles_knockback_heights[4] = {
#include "data_inc/D_L10_002B1100.inc"
};

MobyTypeInfo ExpatGuard_typeInfo[1] = {
#include "data_inc/ExpatGuard_typeInfo.inc"
};
