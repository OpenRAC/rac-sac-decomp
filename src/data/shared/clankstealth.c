MobyTypeInfo CLANKSTEALTH_SegmentController_typeInfo[1] = {
#include "data_inc/CLANKSTEALTH_SegmentController_typeInfo.inc"
};

/* Enemies that were taken out unseen. */
u32 stealth_enemies[48] = {0}; /* D_L01_0026B520 */

u32 stealth_enemy_count[1] = {0}; /* D_L01_0026B5E0 */

/* Experience multiplier of a run of stealth kills. */
f32 stealth_multiplier[1] = {
#include "data_inc/D_L01_0026B5E4.inc"
};

u8 stealth_was_broken[1] = {0}; /* D_L01_0026B5E8 */

u8 stealth_experience_enabled[3] = {
#include "data_inc/D_L01_0026B5E9.inc"
};

/* Enemies in the ring of rewarded takedowns. */
u32 stealth_rewarded_count[1] = {0}; /* D_L01_0026B5EC */

/* Next place in the ring of rewarded takedowns. */
u32 stealth_rewarded_next[2] = {0}; /* D_L01_0026B5F0 */

/* Text that floats up from an enemy. */
FloatUpTextConfig stealth_text_config[1] = {
#include "data_inc/D_L01_0026B5F8.inc"
};

char clankstealth_segment_controller_class_name[32] = {
#include "data_inc/D_L01_002A6EC0.inc"
};

char clankstealth_segment_controller_pvars_name[40] = {
#include "data_inc/D_L01_002AAA20.inc"
};

/* Experience of each level. */
u32 stealth_completion_experience[30] = {
#include "data_inc/D_L01_002AB550.inc"
};
