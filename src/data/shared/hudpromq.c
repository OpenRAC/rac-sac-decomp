/* Type of the message on display. */
s32 prompt_type[1] = {0}; /* D_L01_0026A528 */

/* Horizontal shift of the prompt window. */
s32 prompt_offset_x[1] = {0}; /* D_L01_0026A52C */

/* Vertical shift of the prompt window. */
s32 prompt_offset_y[1] = {0}; /* D_L01_0026A530 */

/* Frames that the prompt stays on screen. */
u32 prompt_frames_left[1] = {0}; /* D_L01_0026A534 */

/* Updates before a new prompt accepts a button. */
u32 prompt_input_delay[1] = {
#include "data_inc/D_L01_0026A538.inc"
};

s32 prompt_input_delay_left[1] = {0}; /* D_L01_0026A53C */

s32 prompt_is_open[1] = {0}; /* D_L01_0026A540 */

/* Text that the window was laid out for. */
u32 prompt_shown_text[1] = {0}; /* D_L01_0026A544 */

/* Label of the button. */
TextAddress prompt_button_text[1] = {0}; /* D_L01_0026A548 */

/* Whether the player pressed the button. */
u32 prompt_was_dismissed[1] = {0}; /* D_L01_0026A54C */

/* Window size in use. */
s32 prompt_layout[1] = {0}; /* D_L01_0026A554 */

/* Widgets of the prompt window in each size, followed by the last message. */
DialogLayout prompt_layouts[4] = {
#include "data_inc/D_L01_0026A558.inc"
};

/* Number of the last message shown. */
s32 prompt_last_message[1] = {0}; /* D_L01_0026A5B8 */

/* Text of the last message shown. */
TextAddress prompt_last_text[1] = {0}; /* D_L01_0026A5BC */

/* Lets the queue of prompts run. */
u8 HUDPROMQ_G_OkToShow[2] = {
#include "data_inc/HUDPROMQ_G_OkToShow.inc"
};
