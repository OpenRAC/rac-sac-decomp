/* The middle values say that the camera flies. */
u32 debug_camera_state[1] = {0}; /* D_L01_0024D1F0 */

/* Lets one frame pass while the debug camera stops the time. */
u8 debug_camera_single_step[1] = {0}; /* D_L01_0024D1F4 */

/* The debug camera stops the time of the game. */
u8 debug_camera_pauses[3] = {0}; /* D_L01_0024D1F5 */

/* The pause ends when the button is held for this long. */
f32 debug_camera_hold_time[1] = {0}; /* D_L01_0024D1F8 */

/* Controller context that the debug camera reads. */
u32 debug_camera_context[1] = {
#include "data_inc/D_L01_0024D1FC.inc"
};

/* Context to enter when the buttons of the switch are released. */
u32 debug_camera_next_context[1] = {0}; /* D_L01_0024D200 */

/* Doubled and halved by two buttons. */
f32 debug_camera_speed[1] = {
#include "data_inc/D_L01_0024D204.inc"
};

/* Puts the player in front of the flying camera. */
u8 debug_camera_moves_player[4] = {0}; /* D_L01_0024D208 */
