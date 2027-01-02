/* How often the scanner has refused a bot. */
u32 gadget_bot_scanner_refusals[1] = {0}; /* D_L20_00206AE8 */

/* Vertices of the tapered box of the scan effect. */
DataAddress gadget_bot_scanner_beam_mesh[1] = {0}; /* D_L20_00206AEC */

char gadget_bot_scanner_class_name[24] = {
#include "data_inc/D_L20_0023C7F0.inc"
};

/* Name of the help text about the scanner. */
char gadget_bot_scanner_help[24] = {
#include "data_inc/D_L20_0023C870.inc"
};

Vec2 gadget_bot_scanner_texture_scale[1] = {
#include "data_inc/D_L20_0023C888.inc"
};

char gadget_bot_scanner_pvars_name[24] = {
#include "data_inc/D_L20_0023DDF0.inc"
};

/* Colors of the scan effect, refused and passed. */
u32 gadget_bot_scanner_mesh_colors[2] = {
#include "data_inc/D_L20_0023E168.inc"
};

/* Colors of the fan of light, refused and passed. */
u32 gadget_bot_scanner_fan_colors[2] = {
#include "data_inc/D_L20_0023E170.inc"
};

MobyTypeInfo GadgetBotScanner_typeInfo[1] = {
#include "data_inc/GadgetBotScanner_typeInfo.inc"
};
