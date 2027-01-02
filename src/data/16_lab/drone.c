/* Bytes that the states of a drone keep between two frames. */
s32 drone_state_data_size[1] = {0}; /* D_L16_002762B8 */

char drone_class_name[8] = {
#include "data_inc/D_L16_002B3C00.inc"
};

char drone_scrap_class_name[16] = {
#include "data_inc/D_L16_002B3C70.inc"
};

char drone_shot_class_name[16] = {
#include "data_inc/D_L16_002B3CE8.inc"
};

char drone_pvars_name[16] = {
#include "data_inc/D_L16_002B8A78.inc"
};

char drone_shot_pvars_name[16] = {
#include "data_inc/D_L16_002B8A88.inc"
};

VectorSlot drone_first_gun_offset[1] = {
#include "data_inc/D_L16_002B8A98.inc"
};

VectorSlot drone_second_gun_offset[1] = {
#include "data_inc/D_L16_002B8AA8.inc"
};

NavigateParams drone_patrol_navigation[1] = {
#include "data_inc/D_L16_002B8AB8.inc"
};

/* Movement, turning and speed of the drone when it searches, aims or enters. */
NavigateParams drone_navigation[1] = {
#include "data_inc/D_L16_002B8AE8.inc"
};

/* What the drone sees and hears. */
Alert_Config drone_alert[1] = {
#include "data_inc/D_L16_002B8B18.inc"
};

BasicActivatedIdleConfig drone_idle[1] = {0}; /* D_L16_002B8B48 */

EnemyPatrolConfig drone_patrol[1] = {
#include "data_inc/D_L16_002B8B50.inc"
};

FireProjectileWithTurnConfig drone_fire[1] = {
#include "data_inc/D_L16_002B8B70.inc"
};

DroneSuspiciousConfig drone_suspicious[1] = {
#include "data_inc/D_L16_002B8BC0.inc"
};

ReallyBasicGetHitConfig drone_get_hit[1] = {
#include "data_inc/D_L16_002B8BD0.inc"
};

BasicGetHitConfig drone_death[1] = {
#include "data_inc/D_L16_002B8BE0.inc"
};

/* Animations of the knockback that starts when a hit destroys the drone. */
LaunchAnims drone_launch_animations[2] = {
#include "data_inc/D_L16_002B8BF8.inc"
};

StrafeConfig drone_strafe[1] = {
#include "data_inc/D_L16_002B8C00.inc"
};

HypnotizedConfig drone_hypnotized[1] = {
#include "data_inc/D_L16_002B8C70.inc"
};

KnucklesKnockbackConfig drone_knuckles_knockback[1] = {
#include "data_inc/D_L16_002B8C88.inc"
};

RewardInfo drone_reward_info[1] = {
#include "data_inc/D_L16_002B8CB0.inc"
};

u32 drone_sounds[4] = {
#include "data_inc/D_L16_002B8CC0.inc"
};

f32 drone_shot_times[2] = {
#include "data_inc/D_L16_002BB8A0.inc"
};

f32 drone_knuckles_knockback_speeds[4] = {
#include "data_inc/D_L16_002BB8A8.inc"
};

/* Knockback heights of the knuckles, indexed by the strength of the damage. */
f32 drone_knuckles_heights[4] = {
#include "data_inc/D_L16_002BB8B8.inc"
};

MobyTypeInfo DroneScrap_typeInfo[1] = {
#include "data_inc/DroneScrap_typeInfo.inc"
};

MobyTypeInfo DroneShot_typeInfo[1] = {
#include "data_inc/DroneShot_typeInfo.inc"
};

MobyTypeInfo Drone_typeInfo[1] = {
#include "data_inc/Drone_typeInfo.inc"
};

VirtualEntry _vt$10Drone_Fire[20] = {
#include "data_inc/_vt$10Drone_Fire.inc"
};

VirtualEntry _vt$10Drone_Idle[16] = {
#include "data_inc/_vt$10Drone_Idle.inc"
};

VirtualEntry _vt$11Drone_Death[17] = {
#include "data_inc/_vt$11Drone_Death.inc"
};

VirtualEntry _vt$11Drone_Intro[17] = {
#include "data_inc/_vt$11Drone_Intro.inc"
};

VirtualEntry _vt$12DroneContent[7] = {
#include "data_inc/_vt$12DroneContent.inc"
};

VirtualEntry _vt$12Drone_Disarm[16] = {
#include "data_inc/_vt$12Drone_Disarm.inc"
};

VirtualEntry _vt$12Drone_GetHit[16] = {
#include "data_inc/_vt$12Drone_GetHit.inc"
};

VirtualEntry _vt$12Drone_Patrol[18] = {
#include "data_inc/_vt$12Drone_Patrol.inc"
};

VirtualEntry _vt$15DroneHypnotized[16] = {
#include "data_inc/_vt$15DroneHypnotized.inc"
};

VirtualEntry _vt$16Drone_Suspicious[16] = {
#include "data_inc/_vt$16Drone_Suspicious.inc"
};

VirtualEntry _vt$21DroneStrafeController[18] = {
#include "data_inc/_vt$21DroneStrafeController.inc"
};

VirtualEntry _vt$22DroneKnucklesKnockback[17] = {
#include "data_inc/_vt$22DroneKnucklesKnockback.inc"
};

VirtualEntry _vt$23DroneStrafeBetweenShots[17] = {
#include "data_inc/_vt$23DroneStrafeBetweenShots.inc"
};

VirtualEntry _vt$24DroneStrafeTowardsTarget[17] = {
#include "data_inc/_vt$24DroneStrafeTowardsTarget.inc"
};

VirtualEntry _vt$9Drone_Arm[16] = {
#include "data_inc/_vt$9Drone_Arm.inc"
};
