/* How often the player moved again after a long wait. */
u32 skyscrapers_help_idle_count[1] = {0}; /* D_L04_0028AEA8 */

/* The help about the camera was not shown yet. */
u8 skyscrapers_help_camera_pending[4] = {
#include "data_inc/D_L04_0028AEAC.inc"
};

char skyscrapers_help_manager_class_name[24] = {
#include "data_inc/D_L04_002C9E60.inc"
};

char skyscrapers_bomb_help_name[32] = {
#include "data_inc/D_L04_002C9EE0.inc"
};

char skyscrapers_camera_help_name[24] = {
#include "data_inc/D_L04_002C9F00.inc"
};

char skyscrapers_ninja_disappear_help_name[24] = {
#include "data_inc/D_L04_002C9F18.inc"
};

char skyscrapers_first_ninja_wave_help_name[16] = {
#include "data_inc/D_L04_002C9F30.inc"
};

char skyscrapers_second_ninja_wave_help_name[16] = {
#include "data_inc/D_L04_002C9F40.inc"
};

char skyscrapers_help_manager_pvars_name[32] = {
#include "data_inc/D_L04_002CE1E8.inc"
};

MobyTypeInfo SkyscrapersHelpManager_typeInfo[1] = {
#include "data_inc/SkyscrapersHelpManager_typeInfo.inc"
};
