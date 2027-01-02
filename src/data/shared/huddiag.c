/* Horizontal shift of the dialog window. */
s32 dialog_offset_x[1] = {0}; /* D_L01_0026A468 */

/* Vertical shift of the dialog window. */
s32 dialog_offset_y[1] = {0}; /* D_L01_0026A46C */

/* Frames that the dialog stays on screen. */
u32 dialog_frames_left[1] = {0}; /* D_L01_0026A470 */

/* Type of the dialog, which decides its buttons. */
u32 dialog_type[1] = {
#include "data_inc/D_L01_0026A474.inc"
};

/* Updates before a new dialog accepts a button. */
s32 dialog_input_delay[1] = {
#include "data_inc/D_L01_0026A478.inc"
};

s32 dialog_input_delay_left[1] = {0}; /* D_L01_0026A47C */

s32 dialog_is_open[1] = {0}; /* D_L01_0026A480 */

/* Label of the first button. */
TextAddress dialog_accept_text[1] = {0}; /* D_L01_0026A484 */

/* Label of the second button. */
TextAddress dialog_cancel_text[1] = {0}; /* D_L01_0026A488 */

/* Answer that the pressed button gave. */
u32 dialog_answer[1] = {0}; /* D_L01_0026A48C */

/* Frames that the dialog stays hidden. */
u32 dialog_hide_frames[1] = {0}; /* D_L01_0026A490 */

/* Window size in use. */
u32 dialog_layout[1] = {0}; /* D_L01_0026A494 */

/* Widgets of the dialog window in each size. */
DialogLayout dialog_layouts[6] = {
#include "data_inc/D_L01_0026A498.inc"
};

/* Jump table of a switch. */
u32 switch_huddiag_update[8] = {
#include "data_inc/D_L01_002A10F0.inc"
};
