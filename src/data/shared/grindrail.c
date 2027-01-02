/* Debug switch. */
u8 grindrail_draw_on_enter[1] = {0}; /* D_L03_00296A26 */

/* Debug switch. */
u8 grindrail_draw_on_update[1] = {0}; /* D_L03_00296A27 */

/* Jump table of a switch. */
u32 switch_grindrail_change_substates[10] = {
#include "data_inc/D_L03_002D37A0.inc"
};

/* By the side that the hero leans to. */
u32 grindrail_lean_animations[6] = {
#include "data_inc/D_L03_002D37C8.inc"
};

/* Jump table of a switch. */
u32 switch_grindrail_update_substates[10] = {
#include "data_inc/D_L03_002D37E0.inc"
};

/* Half the box where he can step on a rail. */
VectorSlot grindrail_box_half_extent[1] = {
#include "data_inc/D_L03_002D8B68.inc"
};

/* Three offsets and two angles of the camera. */
f32 grindrail_default_pose[6] = {
#include "data_inc/D_L03_002D8B78.inc"
};

/* The springs of the five values of the pose. */
f32 grindrail_pose_spring_rates[6] = {
#include "data_inc/D_L03_002D8B90.inc"
};

/* What a weight of one adds to each value of the pose. */
f32 grindrail_pose_scales[6] = {
#include "data_inc/D_L03_002D8BA8.inc"
};

s32 g_grindrail_controllerCount[1] = {0}; /* g_grindrail_controllerCount */

DataAddress g_grindrail_controllers[1] = {0}; /* g_grindrail_controllers */

/* Debug switch. */
u8 g_grindrail_draw_rail[1] = {0}; /* g_grindrail_draw_rail */

u8 g_grindrail_inGrindlock[1] = {0}; /* g_grindrail_inGrindlock */
