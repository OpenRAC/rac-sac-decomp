MobyAddress zilla_bot_wave_instance[1] = {0}; /* D_L05_002038DC */

s32 zilla_bot_wave_edge_system[1] = {
#include "data_inc/D_L05_002038E0.inc"
};

s32 zilla_bot_wave_debris_system[1] = {
#include "data_inc/D_L05_002038E4.inc"
};

s32 zilla_bot_wave_smoke_system[1] = {
#include "data_inc/D_L05_002038E8.inc"
};

/* Hits of the waves since the help text was last shown. */
s32 zilla_bot_wave_hit_count[1] = {0}; /* D_L05_002038EC */

GENPAR_UVColorRotVelGravConfigSlot zilla_bot_wave_edge_config[1] = {
#include "data_inc/D_L05_002038F0.inc"
};

FireSmokeConfig zilla_bot_wave_smoke_config[1] = {
#include "data_inc/D_L05_00203948.inc"
};

FireSmokeMotion zilla_bot_wave_smoke_motion[1] = {
#include "data_inc/D_L05_00203980.inc"
};

char zilla_bot_wave_class_name[16] = {
#include "data_inc/D_L05_00237CD0.inc"
};

char zilla_bot_wave_dodge_help_text[24] = {
#include "data_inc/D_L05_00237D48.inc"
};

DEBRIS_ConfigSlot zilla_bot_wave_debris_config[1] = {
#include "data_inc/D_L05_00239258.inc"
};

MobyTypeInfo ZillaBotWave_typeInfo[1] = {
#include "data_inc/ZillaBotWave_typeInfo.inc"
};
