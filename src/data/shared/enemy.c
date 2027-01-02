/* Target record looked at last. */
DataAddress enemy_target_cursor[1] = {
#include "data_inc/D_L01_0024D614.inc"
};

/* End of the target records, where the cursor starts again. */
DataAddress enemy_target_end[1] = {
#include "data_inc/D_L01_0024D618.inc"
};

MobyTypeAddress enemy_tangle_vine_moby_type[1] = {0}; /* D_L01_0026B700 */

char enemy_controller_class_name[16] = {
#include "data_inc/D_L01_002A7558.inc"
};

char enemy_wave_class_name[16] = {
#include "data_inc/D_L01_002A75D0.inc"
};

u32 D_L01_002A7648[2] = {0}; /* D_L01_002A7648 */

/* Jump table of a switch. */
u32 switch_enemy_wave_update[5] = {
#include "data_inc/D_L01_002A7650.inc"
};

char enemy_controller_setup_name[24] = {
#include "data_inc/D_L01_002AA9D8.inc"
};

char enemy_wave_pvars_name[16] = {
#include "data_inc/D_L01_002AABD8.inc"
};

char enemy_controller_pvars_name[24] = {
#include "data_inc/D_L01_002ABB70.inc"
};

MobyTypeAddress enemy_dropship_moby_type[1] = {0}; /* D_L08_001F005C */

char enemy_dropship_class_name[16] = {
#include "data_inc/D_L08_00223298.inc"
};

char enemy_dropship_pvars_name[24] = {
#include "data_inc/D_L08_002246F8.inc"
};

/* Place below the dropship where the robots start. */
VectorSlot enemy_dropship_drop_offset[1] = {
#include "data_inc/D_L08_00224748.inc"
};

/* Name hashes of the sounds. */
u32 enemy_dropship_sounds[4] = {
#include "data_inc/D_L08_00224758.inc"
};

MobyTypeInfo EnemyController_typeInfo[1] = {
#include "data_inc/EnemyController_typeInfo.inc"
};

MobyTypeInfo EnemyDropship_typeInfo[1] = {
#include "data_inc/EnemyDropship_typeInfo.inc"
};

MobyTypeInfo EnemyWave_typeInfo[1] = {
#include "data_inc/EnemyWave_typeInfo.inc"
};

VirtualEntry _vt$11EnemyPatrol[18] = {
#include "data_inc/_vt$11EnemyPatrol.inc"
};

VirtualEntry _vt$12EnemyContent[7] = {
#include "data_inc/_vt$12EnemyContent.inc"
};

VirtualEntry _vt$13EnemyTakeDown[17] = {
#include "data_inc/_vt$13EnemyTakeDown.inc"
};

VirtualEntry _vt$19EnemyPatrolNavigate[18] = {
#include "data_inc/_vt$19EnemyPatrolNavigate.inc"
};

u32 g_enemyMobysCanUpdate[1] = {
#include "data_inc/g_enemyMobysCanUpdate.inc"
};
