/* Movement at a walk. */
NavigateParams expat_walk_navigation[1] = {
#include "data_inc/D_L10_002B0A50.inc"
};

/* Movement at a run. */
NavigateParams expat_run_navigation[1] = {
#include "data_inc/D_L10_002B0A80.inc"
};

/* Movement sideways. */
NavigateParams expat_strafe_navigation[1] = {
#include "data_inc/D_L10_002B0AB0.inc"
};

NavigateParams expat_back_away_navigation[1] = {
#include "data_inc/D_L10_002B0AE0.inc"
};

EnemyTakeDownConfig expat_take_down[1] = {
#include "data_inc/D_L10_002B0B10.inc"
};

BasicGetHitConfig expat_small_hit[1] = {
#include "data_inc/D_L10_002B0B20.inc"
};

BasicGetHitConfig expat_big_hit[1] = {
#include "data_inc/D_L10_002B0B38.inc"
};

/* Noise of a hit that others can hear. */
AudioEventParams expat_hit_noise[1] = {
#include "data_inc/D_L10_002B0B50.inc"
};

/* Noise of the explosion that others can hear. */
AudioEventParams expat_explode_noise[1] = {
#include "data_inc/D_L10_002B0B68.inc"
};

/* Noise of a shot that others can hear. */
AudioEventParams expat_fire_noise[1] = {
#include "data_inc/D_L10_002B0B80.inc"
};

/* Noise of the laser bolts that others can hear. */
AudioEventParams expat_laser_noise[1] = {
#include "data_inc/D_L10_002B0B98.inc"
};

BasicTurnToTargetConfig expat_turn_to_target[1] = {
#include "data_inc/D_L10_002B0BB0.inc"
};

/* How he sees and hears. */
Alert_Config expat_alert[1] = {
#include "data_inc/D_L10_002B0BC0.inc"
};

/* Pose and spread of the arm that fires. */
FireShoulderInfo expat_fire_shoulder[1] = {
#include "data_inc/D_L10_002B0BF0.inc"
};

/* Name hashes of the sounds. */
u32 expat_sounds[2] = {
#include "data_inc/D_L10_002B0C48.inc"
};

u32 D_L17_0022ED2C[1] = {0}; /* D_L17_0022ED2C */

f32 G_ExpatShared_BackAwayAnimSpeed[1] = {
#include "data_inc/G_ExpatShared_BackAwayAnimSpeed.inc"
};

BackAwayConfig G_ExpatShared_BackAwayConfig[1] = {
#include "data_inc/G_ExpatShared_BackAwayConfig.inc"
};

BasicChaseConfig G_ExpatShared_ChaseConfig[1] = {
#include "data_inc/G_ExpatShared_ChaseConfig.inc"
};

f32 G_ExpatShared_ControllerRadius[1] = {
#include "data_inc/G_ExpatShared_ControllerRadius.inc"
};

CuffLinkBombConfig G_ExpatShared_CuffLinkBombConfig[1] = {
#include "data_inc/G_ExpatShared_CuffLinkBombConfig.inc"
};

ConditionalMeleeConfig G_ExpatShared_MeleeConfig[1] = {
#include "data_inc/G_ExpatShared_MeleeConfig.inc"
};
