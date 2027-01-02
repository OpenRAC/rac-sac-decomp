/* Largest memory that a state of the state machine needs. */
s32 kingpin_state_memory_size[1] = {0}; /* D_L10_0026E0C4 */

/* Texture of the mark above his head. */
u32 kingpin_mark_first_texture[1] = {0}; /* D_L10_0026E0C8 */

/* Texture of the mark above his head. */
u32 kingpin_mark_second_texture[1] = {0}; /* D_L10_0026E0CC */

u32 kingpin_light_material[2] = {0}; /* D_L10_0026E0D0 */

char kingpin_class_name[8] = {
#include "data_inc/D_L10_002AAC10.inc"
};

/* Shown when he gets too far away. */
char kingpin_escape_hint[24] = {
#include "data_inc/D_L10_002AAD10.inc"
};

char kingpin_suspicious_zone_class_name[24] = {
#include "data_inc/D_L10_002AAD28.inc"
};

char kingpin_pvars_name[16] = {
#include "data_inc/D_L10_002ADF88.inc"
};

char kingpin_suspicious_zone_pvars_name[32] = {
#include "data_inc/D_L10_002AEA50.inc"
};

/* How he sees and hears. */
Alert_Config kingpin_alert[1] = {
#include "data_inc/D_L10_002AEB28.inc"
};

MobyTypeInfo KingpinSuspiciousZone_typeInfo[1] = {
#include "data_inc/KingpinSuspiciousZone_typeInfo.inc"
};

MobyTypeInfo Kingpin_typeInfo[1] = {
#include "data_inc/Kingpin_typeInfo.inc"
};

VirtualEntry _vt$14KingpinContent[7] = {
#include "data_inc/_vt$14KingpinContent.inc"
};
