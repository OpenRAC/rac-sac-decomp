MobyAddress dam_controller_moby[1] = {0}; /* D_L27_0020B730 */

u8 dam_crack_scene_shown[1] = {0}; /* D_L27_0020B734 */

u8 dam_plug_scene_shown[3] = {0}; /* D_L27_0020B735 */

MobyTypeAddress dam_cow_moby_type[1] = {0}; /* D_L27_0020B738 */

/* Times that a cow ran into the player. */
u32 dam_cow_hit_count[1] = {0}; /* D_L27_0020B73C */

u32 dam_cow_last_hit_frame[1] = {0}; /* D_L27_0020B740 */

MobyTypeAddress dam_pill_moby_type[1] = {0}; /* D_L27_0020BA38 */

MobyAddress dam_plane_moby[1] = {0}; /* D_L27_0020BA3C */

MobyTypeAddress dam_plane_gas_moby_type[1] = {0}; /* D_L27_0020BA40 */

/* Where the last cloud was dropped. */
f32 dam_plane_gas_last_x[1] = {0}; /* D_L27_0020BA44 */

s32 dam_plane_gas_system[1] = {
#include "data_inc/D_L27_0020BA48.inc"
};

MobyTypeAddress dam_sponge_moby_type[1] = {0}; /* D_L27_0020BAA8 */

char dam_controller_class_name[16] = {
#include "data_inc/D_L27_00240E10.inc"
};

char dam_cow_class_name[8] = {
#include "data_inc/D_L27_00240E88.inc"
};

char dam_intro_class_name[16] = {
#include "data_inc/D_L27_00240EF8.inc"
};

char dam_pill_class_name[8] = {
#include "data_inc/D_L27_00241058.inc"
};

char dam_plane_class_name[16] = {
#include "data_inc/D_L27_002410C8.inc"
};

char dam_plane_gas_class_name[16] = {
#include "data_inc/D_L27_00241140.inc"
};

char dam_sponge_class_name[16] = {
#include "data_inc/D_L27_00241248.inc"
};

char dam_controller_pvars_name[24] = {
#include "data_inc/D_L27_00242798.inc"
};

/* Place of the controller in front of a leak. */
VectorSlot dam_controller_leak_offset[1] = {
#include "data_inc/D_L27_002427B0.inc"
};

SpringParamsSlot dam_cow_turn_spring[1] = {
#include "data_inc/D_L27_002427F0.inc"
};

char dam_intro_pvars_name[16] = {
#include "data_inc/D_L27_00242800.inc"
};

CameraShot dam_intro_shots[3] = {
#include "data_inc/D_L27_00242810.inc"
};

NavigateParams dam_pill_navigation[1] = {
#include "data_inc/D_L27_002429E0.inc"
};

char dam_plane_pvars_name[16] = {
#include "data_inc/D_L27_00242A10.inc"
};

/* Size of a cloud and distance from one to the next. */
VectorSlot dam_plane_gas_size[1] = {
#include "data_inc/D_L27_00242A20.inc"
};

/* Name hashes of the sounds. */
u32 dam_sponge_sounds[10] = {
#include "data_inc/D_L27_00242A58.inc"
};

TEntryVTableSlot dam_sponge_target_callbacks[1] = {
#include "data_inc/D_L27_00242A80.inc"
};

NavigateParams dam_sponge_navigation[1] = {
#include "data_inc/D_L27_00242A90.inc"
};

MobyTypeInfo DamController_typeInfo[1] = {
#include "data_inc/DamController_typeInfo.inc"
};

MobyTypeInfo DamCow_typeInfo[1] = {
#include "data_inc/DamCow_typeInfo.inc"
};

MobyTypeInfo DamIntro_typeInfo[1] = {
#include "data_inc/DamIntro_typeInfo.inc"
};

MobyTypeInfo DamPill_typeInfo[1] = {
#include "data_inc/DamPill_typeInfo.inc"
};

MobyTypeInfo DamPlaneGas_typeInfo[1] = {
#include "data_inc/DamPlaneGas_typeInfo.inc"
};

MobyTypeInfo DamPlane_typeInfo[1] = {
#include "data_inc/DamPlane_typeInfo.inc"
};

MobyTypeInfo DamSponge_typeInfo[1] = {
#include "data_inc/DamSponge_typeInfo.inc"
};
