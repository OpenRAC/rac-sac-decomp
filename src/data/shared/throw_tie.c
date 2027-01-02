/* Turn of the tie towards its target. */
SpringParams throw_tie_steering[1] = {
#include "data_inc/D_L01_0026CB10.inc"
};

/* Whether the level holds the type that the tie aims at first. */
u8 throw_tie_level_has_targets[1] = {0}; /* D_L01_0026CB24 */

u8 throw_tie_level_has_tethers[3] = {0}; /* D_L01_0026CB25 */

s32 throw_tie_trail_system[1] = {0}; /* D_L01_0026CB28 */

s32 throw_tie_burst_system[1] = {0}; /* D_L01_0026CB2C */

/* Square of the distance at which the ribbon gets a new joint. */
f32 throw_tie_ribbon_min_distance_squared[1] = {
#include "data_inc/D_L01_0026CB30.inc"
};

u32 D_L01_002A9E38[2] = {0}; /* D_L01_002A9E38 */

/* Jump table of a switch. */
u32 switch_throw_tie_release[8] = {
#include "data_inc/D_L01_002A9E40.inc"
};

char throw_tie_pull_out_hint[24] = {
#include "data_inc/D_L01_002A9E60.inc"
};

AudioEventParams throw_tie_bounce_noise[1] = {
#include "data_inc/D_L01_002AE330.inc"
};

/* Place of the tie in the hand. */
VectorSlot throw_tie_hand_offset[1] = {
#include "data_inc/D_L01_002AE348.inc"
};

/* Spot at the player where the tie comes back to. */
VectorSlot throw_tie_return_offset[1] = {
#include "data_inc/D_L01_002AE358.inc"
};

/* Place of the tie in the hand after it was caught. */
VectorSlot throw_tie_caught_offset[1] = {
#include "data_inc/D_L01_002AE368.inc"
};

/* How the tie steers close to its target. */
SpringParamsSlot throw_tie_near_target_spring[1] = {
#include "data_inc/D_L01_002AE378.inc"
};

/* How fast the tie turns its up axis. */
SpringParamsSlot throw_tie_up_spring[1] = {
#include "data_inc/D_L01_002AE388.inc"
};

u32 throw_tie_sounds[6] = {
#include "data_inc/D_L01_002AE398.inc"
};

PLAYER_AutoAimConfigSlot throw_tie_auto_aim[1] = {
#include "data_inc/D_L01_002AE3B0.inc"
};

/* Trail of the lowest kind. */
RIBBON_LinearSettings throw_tie_first_trail_ribbon[1] = {
#include "data_inc/D_L01_002AE3D0.inc"
};

/* Trail of the two middle kinds. */
RIBBON_LinearSettings throw_tie_middle_trail_ribbon[1] = {
#include "data_inc/D_L01_002AE3F8.inc"
};

/* Second ribbon of the two middle kinds. */
RIBBON_LinearSettings throw_tie_middle_burst_ribbon[1] = {
#include "data_inc/D_L01_002AE420.inc"
};

/* Trail of the upper kinds. */
RIBBON_LinearSettings throw_tie_last_trail_ribbon[1] = {
#include "data_inc/D_L01_002AE448.inc"
};

/* Second ribbon of the upper kinds. */
RIBBON_LinearSettings throw_tie_last_burst_ribbon[1] = {
#include "data_inc/D_L01_002AE470.inc"
};

/* Joint of each blade. */
u32 throw_tie_blade_joints[4] = {
#include "data_inc/D_L01_002AE498.inc"
};

/* How many ties a throw has, by gadget level. */
ThrowTieLevel throw_tie_levels[4] = {
#include "data_inc/D_L01_002AE4A8.inc"
};

MobyTypeInfo ThrowTie_typeInfo[1] = {
#include "data_inc/ThrowTie_typeInfo.inc"
};
