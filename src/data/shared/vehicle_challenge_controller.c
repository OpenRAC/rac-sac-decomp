u32 vehicle_challenge_current[1] = {0}; /* D_L08_001F06A8 */

f32 vehicle_challenge_time_left[1] = {0}; /* D_L08_001F06AC */

/* Time left when the player passed the continue point. */
u32 vehicle_challenge_continue_time[1] = {0}; /* D_L08_001F06B4 */

u8 vehicle_challenge_quit_requested[1] = {0}; /* D_L08_001F06B8 */

u8 vehicle_challenge_reset_requested[1] = {0}; /* D_L08_001F06B9 */

/* Set when the trigger that held the challenge back is gone. */
u8 vehicle_challenge_started_by_trigger[2] = {0}; /* D_L08_001F06BA */

f32 vehicle_challenge_time_limit[1] = {0}; /* D_L08_001F06BC */

u32 vehicle_challenge_ring_goal[1] = {0}; /* D_L08_001F06C0 */

char vehicle_challenge_controller_class_name[32] = {
#include "data_inc/D_L08_00223AA0.inc"
};

char vehicle_challenge_controller_pvars_name[32] = {
#include "data_inc/D_L08_00224368.inc"
};

/* Set until the player acknowledges the won challenge. */
u8 vehicle_challenge_completed[1] = {0}; /* D_L17_001FA91C */

/* Set until the player acknowledges the lost challenge. */
u8 vehicle_challenge_failed[3] = {0}; /* D_L17_001FA91D */

MobyTypeInfo VehicleChallengeController_typeInfo[1] = {
#include "data_inc/VehicleChallengeController_typeInfo.inc"
};
