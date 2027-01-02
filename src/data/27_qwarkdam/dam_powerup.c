DataAddress dam_powerup_bubble_vertices[1] = {0}; /* D_L27_0020BA4C */

DataAddress dam_powerup_shell_vertices[1] = {0}; /* D_L27_0020BA50 */

u32 dam_powerup_sphere_vertex_count[1] = {0}; /* D_L27_0020BA54 */

s32 dam_powerup_dust_system[1] = {
#include "data_inc/D_L27_0020BA58.inc"
};

/* Dropped when the first two are gone. */
DataAddress dam_powerup_third_drop[1] = {0}; /* D_L27_0020BA5C */

DataAddress dam_powerup_first_drops[2] = {0}; /* D_L27_0020BA60 */

f32 dam_powerup_drop_delay[1] = {
#include "data_inc/D_L27_0020BA68.inc"
};

u32 dam_powerup_bubble_color[1] = {
#include "data_inc/D_L27_0020BA6C.inc"
};

DUST_Config dam_powerup_collect_dust[1] = {
#include "data_inc/D_L27_0020BA70.inc"
};

char dam_powerup_class_name[16] = {
#include "data_inc/D_L27_002411B8.inc"
};

f32 D_L27_00241230[4] = {
#include "data_inc/D_L27_00241230.inc"
};

Vec2 dam_powerup_bubble_uv_scale[1] = {
#include "data_inc/D_L27_00241240.inc"
};

char dam_powerup_pvars_name[16] = {
#include "data_inc/D_L27_00242760.inc"
};

/* Place from which a powerup is thrown. */
VectorSlot dam_powerup_throw_start[1] = {
#include "data_inc/D_L27_00242A30.inc"
};

FloatRange dam_powerup_scroll_speed[1] = {
#include "data_inc/D_L27_00242A40.inc"
};

/* Object identifier of each kind of powerup. */
u32 dam_powerup_forms[4] = {
#include "data_inc/D_L27_00242A48.inc"
};

MobyTypeInfo DamPowerup_typeInfo[1] = {
#include "data_inc/DamPowerup_typeInfo.inc"
};
