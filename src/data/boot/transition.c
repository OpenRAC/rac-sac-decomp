/* Set on entering a transition and cleared on leaving it. */
s32 transition_running[1] = {0}; /* D_001AAE30 */

/* Counted on every frame and started again at the last step of a transition. */
s32 transition_frame_count[1] = {0}; /* D_001AAE74 */

s32 transition_path_count[1] = {
#include "data_inc/D_001AED5C.inc"
};

s32 transition_path_key_counts[6] = {
#include "data_inc/D_001AED60.inc"
};

/* Number of the path that the ship follows. */
s32 transition_path[1] = {0}; /* D_001AED78 */

/* Number of the key that the ship has passed. */
s32 transition_key[1] = {0}; /* D_001AED7C */

/* Frames since the last key. */
s32 transition_key_frame[1] = {0}; /* D_001AED80 */

s32 transition_frames_per_key[1] = {
#include "data_inc/D_001AED84.inc"
};

/* Frames to wait at the end of a path. */
s32 transition_path_pause[1] = {
#include "data_inc/D_001AED88.inc"
};

/* Frames left of the wait between two paths. */
s32 transition_pause_left[1] = {0}; /* D_001AED8C */

/* Keys of every path of the ship, positions first and rotations behind them. */
TransitionPathKeys transition_path_keys[1] = {
#include "data_inc/D_001AED90.inc"
};

/* Positions of the keys of each path. */
FloatAddress transition_path_positions[6] = {
#include "data_inc/D_001B1A78.inc"
};

/* Rotations of the keys of each path. */
DataAddress transition_path_rotations[6] = {
#include "data_inc/D_001B1A90.inc"
};
