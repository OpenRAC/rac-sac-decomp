/* Package that the shown skin was streamed from. */
DataAddress skin_screen_world[2] = {0}; /* D_L01_00263DF0 */

/* Storage of the items of the skin menu. */
u8 skin_screen_menu_buffer[4096] = {0}; /* D_L01_00263DF8 */

/* Skins of the second character form. */
SkinInfo skin_infos_form_1[10] = {
#include "data_inc/D_L01_00264DF8.inc"
};

/* Skins of the first character form. */
ClankSkinInfos skin_infos_form_0[1] = {
#include "data_inc/D_L01_00264E70.inc"
};

/* Skins of the third character form. */
SkinInfo skin_infos_form_2[4] = {
#include "data_inc/D_L01_00264EC8.inc"
};

/* Skins of the fourth character form. */
SkinInfo skin_infos_form_3[4] = {
#include "data_inc/D_L01_00264EF8.inc"
};

/* Skins of each character form, followed by the placement of the preview. */
SkinList skin_screen_forms[4] = {
#include "data_inc/D_L01_00264F28.inc"
};

/* Places of the preview of the skins. */
PreviewPlacement skin_screen_preview_places[4] = {
#include "data_inc/D_L01_00264F48.inc"
};

PreviewOrtho skin_screen_preview_projection[1] = {
#include "data_inc/D_L01_00264F88.inc"
};

/* Skin of each character form that is worn without a choice. */
s32 skin_screen_default_skins[4] = {
#include "data_inc/D_L01_00264FA0.inc"
};

s32 skin_screen_hide_model[1] = {0}; /* D_L01_00264FB0 */

f32 skin_screen_unused_scale[1] = {
#include "data_inc/D_L01_00264FB4.inc"
};

/* Menu item of the skin on display. */
u32 skin_screen_current_item[1] = {0}; /* D_L01_00264FB8 */

/* Whether the screen browses or asks for a purchase. */
s32 skin_screen_state[1] = {0}; /* D_L01_00264FBC */

/* Angle that the shoulder buttons turn the preview by. */
f32 skin_screen_model_angle[1] = {0}; /* D_L01_00264FC0 */

/* Requests the menu and model of another character form. */
u8 skin_screen_form_changed[4] = {0}; /* D_L01_00264FC4 */

/* Character form on display. */
s32 skin_screen_form[1] = {
#include "data_inc/D_L01_00264FC8.inc"
};

/* Skin on display. */
s32 skin_screen_skin[1] = {0}; /* D_L01_00264FCC */

/* Skin that the player wears. */
s32 skin_screen_worn_skin[1] = {0}; /* D_L01_00264FD0 */

/* Character form that the left and right buttons select. */
s32 skin_screen_form_cursor[1] = {0}; /* D_L01_00264FD4 */

/* Skins of the form on display. */
DataAddress skin_screen_skin_list[1] = {0}; /* D_L01_00264FD8 */

/* Display model of the character form. */
MobyAddress skin_screen_moby[1] = {0}; /* D_L01_00264FDC */

u8 skin_screen_model_ready[4] = {0}; /* D_L01_00264FE0 */

/* Animation compositor of the preview. */
DataAddress skin_screen_compositor[1] = {0}; /* D_L01_00264FE4 */

/* Cleared when the preview changes and never read. */
s16 skin_screen_unk_short[2] = {0}; /* D_L01_00264FE8 */

/* Node that plays the idle animation of the preview. */
DataAddress skin_screen_animation_node[1] = {0}; /* D_L01_00264FEC */

/* Size of the preview of the form on display. */
f32 skin_screen_model_scale[1] = {
#include "data_inc/D_L01_00265044.inc"
};

/* Distance that the preview is moved towards the camera. */
f32 skin_screen_model_distance[2] = {
#include "data_inc/D_L01_00265048.inc"
};

char item_geom_def_allocator_name[80] = {
#include "data_inc/D_L01_002A0610.inc"
};

char skin_cooked_path_format[16] = {
#include "data_inc/D_L01_002A0660.inc"
};

char skin_path_format[8] = {
#include "data_inc/D_L01_002A0670.inc"
};

char skin_groovy_hint[16] = {
#include "data_inc/D_L01_002A0678.inc"
};

/* Text numbers of the help line, ended by zero. */
u32 skin_screen_help_line[6] = {
#include "data_inc/D_L01_002A0688.inc"
};

char skin_price_format[8] = {
#include "data_inc/D_L01_002A06A0.inc"
};

char skin_bolts_format[8] = {
#include "data_inc/D_L01_002A06A8.inc"
};

/* Jump table of a switch. */
u32 switch_is_skin_unlocked[18] = {
#include "data_inc/D_L01_002A06B0.inc"
};

char skin_item_source_text[96] = {
#include "data_inc/D_L01_002A06F8.inc"
};

char skin_compositor_failed_message[72] = {
#include "data_inc/D_L01_002A0758.inc"
};
