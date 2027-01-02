/* Number of live death effects. */
s32 death_sparkles_count[1] = {0}; /* D_L03_00296D60 */

s32 death_sparkles_first_system[1] = {
#include "data_inc/D_L03_00296D64.inc"
};

s32 death_sparkles_second_system[1] = {
#include "data_inc/D_L03_00296D68.inc"
};

s32 death_sparkles_ghost_system[1] = {
#include "data_inc/D_L03_00296D6C.inc"
};

char death_trigger_class_name[16] = {
#include "data_inc/D_L04_002C7510.inc"
};

char death_trigger_pvars_name[24] = {
#include "data_inc/D_L04_002CC6D8.inc"
};

MobyTypeInfo DeathTrigger_typeInfo[1] = {
#include "data_inc/DeathTrigger_typeInfo.inc"
};

VirtualEntry _vt$13DeathSparkles[6] = {
#include "data_inc/_vt$13DeathSparkles.inc"
};

VirtualEntry _vt$17DeathSparklesType[7] = {
#include "data_inc/_vt$17DeathSparklesType.inc"
};

VirtualEntry _vt$5Death[13] = {
#include "data_inc/_vt$5Death.inc"
};
