s32 robot_ninja_electric_line_system[1] = {
#include "data_inc/D_L04_0028AB7C.inc"
};

s32 robot_ninja_trail_system[1] = {
#include "data_inc/D_L04_0028AB80.inc"
};

/* How he runs to a target. */
NavigateParams robot_ninja_run_navigation[1] = {
#include "data_inc/D_L04_0028ABC0.inc"
};

/* How he walks to a target. */
NavigateParams robot_ninja_walk_navigation[1] = {
#include "data_inc/D_L04_0028ABF0.inc"
};

/* The trail of his weapon. */
GENPAR_GCS_PickupTrailConfig robot_ninja_trail[1] = {
#include "data_inc/D_L04_0028AC20.inc"
};

/* The height where the climb began. */
f32 ninja_climb_roof_height[1] = {0}; /* D_L04_0028AC38 */

/* The largest float, for a timer that does not end. */
f32 ninja_spar_endless_time[4] = {
#include "data_inc/D_L04_002C9A80.inc"
};

/* Jump table of a switch. */
u32 switch_ninja_spar_update[8] = {
#include "data_inc/D_L04_002C9A90.inc"
};

/* Jump table of a switch. */
u32 switch_ninja_spar_switch_substate[8] = {
#include "data_inc/D_L04_002C9AB0.inc"
};

/* Jump table of a switch. */
u32 switch_ninja_go_to_target_switch_subtate[8] = {
#include "data_inc/D_L04_002C9AD0.inc"
};

/* Jump table of a switch. */
u32 switch_ninja_reset_get_desired_state[6] = {
#include "data_inc/D_L04_002C9AF0.inc"
};

/* The smoke of his end. */
NinjaSmokeSpiralConfig ninja_destroy_smoke_spiral[1] = {
#include "data_inc/D_L04_002CE260.inc"
};

ClimbStep ninja_climb_roof_steps[6] = {
#include "data_inc/D_L04_002CE298.inc"
};

Zzz_Config ninja_sleep_letters[1] = {
#include "data_inc/D_L04_002CE410.inc"
};

/* The spark along his weapon. */
ElectricLineConfig robot_ninja_electric_line[1] = {
#include "data_inc/D_L04_002CE430.inc"
};

VirtualEntry _vt$10NinjaDeath[17] = {
#include "data_inc/_vt$10NinjaDeath.inc"
};

VirtualEntry _vt$10NinjaReset[16] = {
#include "data_inc/_vt$10NinjaReset.inc"
};

VirtualEntry _vt$10NinjaSleep[16] = {
#include "data_inc/_vt$10NinjaSleep.inc"
};

VirtualEntry _vt$11NinjaAppear[16] = {
#include "data_inc/_vt$11NinjaAppear.inc"
};

VirtualEntry _vt$11NinjaAttack[18] = {
#include "data_inc/_vt$11NinjaAttack.inc"
};

VirtualEntry _vt$11NinjaDefend[16] = {
#include "data_inc/_vt$11NinjaDefend.inc"
};

VirtualEntry _vt$11NinjaVanish[16] = {
#include "data_inc/_vt$11NinjaVanish.inc"
};

VirtualEntry _vt$11NinjaWander[16] = {
#include "data_inc/_vt$11NinjaWander.inc"
};

VirtualEntry _vt$12NinjaDestroy[16] = {
#include "data_inc/_vt$12NinjaDestroy.inc"
};

VirtualEntry _vt$12NinjaTakdown[17] = {
#include "data_inc/_vt$12NinjaTakdown.inc"
};

VirtualEntry _vt$13NinjaHideIdle[16] = {
#include "data_inc/_vt$13NinjaHideIdle.inc"
};

VirtualEntry _vt$14NinjaClimbRoof[16] = {
#include "data_inc/_vt$14NinjaClimbRoof.inc"
};

VirtualEntry _vt$15NinjaGoToTarget[16] = {
#include "data_inc/_vt$15NinjaGoToTarget.inc"
};

VirtualEntry _vt$15NinjaSuspicious[16] = {
#include "data_inc/_vt$15NinjaSuspicious.inc"
};

VirtualEntry _vt$17NinjaBigKnockback[16] = {
#include "data_inc/_vt$17NinjaBigKnockback.inc"
};

VirtualEntry _vt$18NinjaEnterSkylight[16] = {
#include "data_inc/_vt$18NinjaEnterSkylight.inc"
};

VirtualEntry _vt$9NinjaSpar[16] = {
#include "data_inc/_vt$9NinjaSpar.inc"
};
