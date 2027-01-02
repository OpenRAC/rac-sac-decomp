u8 gcsworld_draws_grid[4] = {0}; /* D_L24_002274AC */

f32 gcsworld_grid_draw_depth[1] = {
#include "data_inc/D_L24_002274B0.inc"
};

u8 gcsworld_prints_collider_counts[4] = {0}; /* D_L24_002274B4 */

VectorSlot gcsworld_test_line_start[1] = {0}; /* D_L24_002274B8 */

Vec3 gcsworld_test_line_direction[1] = {
#include "data_inc/D_L24_002274C8.inc"
};

f32 gcsworld_test_line_length[1] = {
#include "data_inc/D_L24_002274D4.inc"
};

f32 gcsworld_test_radius[1] = {
#include "data_inc/D_L24_002274D8.inc"
};

u8 gcsworld_test_line_follows_camera[1] = {0}; /* D_L24_002274DC */

u8 gcsworld_tests_capsule[1] = {0}; /* D_L24_002274DD */

u8 gcsworld_tests_swept_sphere[1] = {0}; /* D_L24_002274DE */

u8 gcsworld_tests_triangle[1] = {0}; /* D_L24_002274DF */

Vec3 gcsworld_test_triangle[3] = {
#include "data_inc/D_L24_002274E0.inc"
};

char gcsworld_move_ties_profile_name[24] = {
#include "data_inc/D_L24_00259B80.inc"
};

char gcsworld_collider_count_format[24] = {
#include "data_inc/D_L24_00259B98.inc"
};

ColliderCallbacks gcsworld_tie_callbacks[1] = {
#include "data_inc/D_L24_0025C828.inc"
};
