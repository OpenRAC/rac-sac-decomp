/* Trigger in which the ninjas may walk. */
DataAddress zilla_bot_ninja_area[1] = {0}; /* D_L05_00203864 */

/* Object that the ninjas walk around. */
MobyAddress zilla_bot_ninja_avoided_moby[1] = {0}; /* D_L05_00203868 */

MobyAddress zilla_bot_ninja_enemy_controller[1] = {0}; /* D_L05_0020386C */

MobyTypeAddress zilla_bot_ninja_building_moby_type[1] = {0}; /* D_L05_00203870 */

s32 zilla_bot_ninja_blast_system[1] = {
#include "data_inc/D_L05_00203874.inc"
};

u8 zilla_bot_ninja_shrink_all[4] = {0}; /* D_L05_00203878 */

/* Attributes that the ninjas add to their entry in the world grid. */
u32 zilla_bot_ninja_grid_attributes[1] = {
#include "data_inc/D_L05_0020387C.inc"
};

/* Time before an attack, longer with the difficulty. */
f32 zilla_bot_ninja_attack_time[2] = {
#include "data_inc/D_L05_00203880.inc"
};

char zilla_bot_ninja_class_name[16] = {
#include "data_inc/D_L05_00237BA0.inc"
};

char zilla_bot_ninja_wait_help_text[32] = {
#include "data_inc/D_L05_00237C18.inc"
};

char zilla_bot_ninja_explode_help_text[32] = {
#include "data_inc/D_L05_00237C38.inc"
};

NavigateParams zilla_bot_ninja_navigation[1] = {
#include "data_inc/D_L05_00239228.inc"
};

MobyTypeInfo ZillaBotNinja_typeInfo[1] = {
#include "data_inc/ZillaBotNinja_typeInfo.inc"
};
