/* Widgets of the inventory screen of one character. */
u32 inventory_widgets_clank[30] = {
#include "data_inc/D_L01_00267138.inc"
};

/* Widgets of the inventory screen of the other character. */
u32 inventory_widgets_ratchet[30] = {
#include "data_inc/D_L01_002671B0.inc"
};

/* Gadget of each slot of the inventory of one character. */
u32 inventory_slots_clank[18] = {
#include "data_inc/D_L01_00267228.inc"
};

/* Gadget of each slot of the inventory of the other character. */
u32 inventory_slots_ratchet[18] = {
#include "data_inc/D_L01_00267270.inc"
};

/* Color cycle of the selected item. */
tHUDCYCLEFX inventory_item_cycle[1] = {
#include "data_inc/D_L01_002672B8.inc"
};

/* Color cycle of the quick select slot, followed by the view of the preview. */
tHUDCYCLEFX inventory_slot_cycle[1] = {
#include "data_inc/D_L01_002672E0.inc"
};

PreviewOrtho inventory_preview_projection[1] = {
#include "data_inc/D_L01_00267308.inc"
};

/* Whether the shown gadget has a group of models. */
u8 inventory_group_found[1] = {0}; /* D_L01_00267320 */

/* Whether the group has a model of the shown item. */
u8 inventory_item_found[3] = {0}; /* D_L01_00267321 */

/* Size of the preview of the current item. */
f32 inventory_model_scale[1] = {
#include "data_inc/D_L01_00267324.inc"
};

/* Angle that the preview has turned by. */
f32 inventory_model_angle[1] = {0}; /* D_L01_00267328 */

/* Turning speed of the preview. */
f32 inventory_turn_speed[1] = {
#include "data_inc/D_L01_0026732C.inc"
};

/* Distance that the preview is moved towards the camera. */
f32 inventory_model_distance[2] = {
#include "data_inc/D_L01_00267330.inc"
};

char ammo_separator[8] = {
#include "data_inc/D_L01_002A0228.inc"
};

/* Text numbers of the help line, ended by zero. */
u32 inventory_upgrade_help_line[6] = {
#include "data_inc/D_L01_002A0D68.inc"
};

char inventory_hint_format[16] = {
#include "data_inc/D_L01_002A0D80.inc"
};

char inventory_progress_format[16] = {
#include "data_inc/D_L01_002A0D90.inc"
};

/* Text numbers of the help line, ended by zero. */
u32 inventory_item_help_line[4] = {
#include "data_inc/D_L01_002A0DA0.inc"
};

/* Text numbers of the help line, ended by zero. */
u32 inventory_list_help_line[6] = {
#include "data_inc/D_L01_002A0DB0.inc"
};

char inventory_word_space[8] = {
#include "data_inc/D_L01_002A0DC8.inc"
};
