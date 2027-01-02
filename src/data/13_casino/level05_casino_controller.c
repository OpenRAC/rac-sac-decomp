/* The moby that runs the casino mission. */
MobyAddress casino_controller[1] = {0}; /* D_L13_0025F1CC */

char level05_casino_controller_class_name[24] = {
#include "data_inc/D_L13_0029A288.inc"
};

/* Help when the target sees through the disguise. */
char casino_recognised_by_mark_text[32] = {
#include "data_inc/D_L13_0029A308.inc"
};

/* One of three shouts at a failure. */
char casino_guard_shout_first_text[24] = {
#include "data_inc/D_L13_0029A328.inc"
};

/* One of three shouts at a failure. */
char casino_guard_shout_second_text[24] = {
#include "data_inc/D_L13_0029A340.inc"
};

/* One of three shouts at a failure. */
char casino_guard_shout_third_text[24] = {
#include "data_inc/D_L13_0029A358.inc"
};

/* Help while the player is disguised. */
char casino_disguised_near_target_text[24] = {
#include "data_inc/D_L13_0029A370.inc"
};

/* One of two hints when the face is too small in the monocle. */
char casino_monocle_zoom_first_text[24] = {
#include "data_inc/D_L13_0029A388.inc"
};

/* One of two hints when the face is too small in the monocle. */
char casino_monocle_zoom_second_text[24] = {
#include "data_inc/D_L13_0029A3A0.inc"
};

/* Hint when the face is not in the middle of the monocle. */
char casino_monocle_centre_text[24] = {
#include "data_inc/D_L13_0029A3B8.inc"
};

/* Hint when the face is seen from the wrong side. */
char casino_monocle_front_text[24] = {
#include "data_inc/D_L13_0029A3D0.inc"
};

/* Help by step of the mission. */
char casino_help_step_0_text[32] = {
#include "data_inc/D_L13_0029A3E8.inc"
};

/* Help by step of the mission. */
char casino_help_step_1_text[24] = {
#include "data_inc/D_L13_0029A408.inc"
};

/* Help by step of the mission. */
char casino_help_step_2_text[24] = {
#include "data_inc/D_L13_0029A420.inc"
};

/* Help by step of the mission. */
char casino_help_step_3_text[32] = {
#include "data_inc/D_L13_0029A438.inc"
};

/* Help by step of the mission. */
char casino_help_step_4_text[24] = {
#include "data_inc/D_L13_0029A458.inc"
};

/* Help by step of the mission. */
char casino_help_step_5_text[24] = {
#include "data_inc/D_L13_0029A470.inc"
};

/* Help by step of the mission. */
char casino_help_step_6_text[24] = {
#include "data_inc/D_L13_0029A488.inc"
};

/* Help by step of the mission. */
char casino_help_step_7_text[32] = {
#include "data_inc/D_L13_0029A4A0.inc"
};

/* Jump table of a switch. */
u32 switch_level05_casino_controller_update[8] = {
#include "data_inc/D_L13_0029A4C0.inc"
};

/* Jump table of a switch. */
u32 switch_level05_casino_controller_update_2[8] = {
#include "data_inc/D_L13_0029A4E0.inc"
};

/* Jump table of a switch. */
u32 switch_level05_casino_controller_update_3[8] = {
#include "data_inc/D_L13_0029A500.inc"
};

char level05_casino_controller_pvars_name[32] = {
#include "data_inc/D_L13_0029CA48.inc"
};

NavigateParams casino_controller_navigation[1] = {
#include "data_inc/D_L13_0029E180.inc"
};

/* What the guard of the mission sees and hears. */
Alert_Config casino_controller_alert[1] = {
#include "data_inc/D_L13_0029E1B0.inc"
};

BasicActivatedIdleConfig casino_controller_idle[1] = {0}; /* D_L13_0029E1E0 */

EnemyPatrolConfig casino_controller_patrol[1] = {
#include "data_inc/D_L13_0029E1E8.inc"
};

ReallyBasicGetHitConfig casino_controller_light_hit[1] = {
#include "data_inc/D_L13_0029E208.inc"
};

ReallyBasicGetHitConfig casino_controller_heavy_hit[1] = {
#include "data_inc/D_L13_0029E218.inc"
};

BasicPlayAnimConfig casino_controller_surprise[1] = {
#include "data_inc/D_L13_0029E228.inc"
};

MobyTypeInfo Level05CasinoController_typeInfo[1] = {
#include "data_inc/Level05CasinoController_typeInfo.inc"
};
