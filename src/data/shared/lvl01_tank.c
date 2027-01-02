s32 tank_energy_charge_system[1] = {
#include "data_inc/D_L01_0026C4C8.inc"
};

/* Memory of the state machine of a tank. */
s32 tank_states_size[1] = {0}; /* D_L01_0026C4CC */

s32 tank_aiming_laser_system[1] = {
#include "data_inc/D_L01_0026C4D0.inc"
};

char lvl01_tank_class_name[16] = {
#include "data_inc/D_L01_002A8930.inc"
};

char lvl01_tank_shot_class_name[16] = {
#include "data_inc/D_L01_002A89B8.inc"
};

char lvl01_tank_pvars_name[16] = {
#include "data_inc/D_L01_002AC470.inc"
};

u32 lvl01_tank_sounds[2] = {
#include "data_inc/D_L01_002AC890.inc"
};

/* Animation of the wait for an attack and of the check for a free line of fire. */
StateAnimation lvl01_tank_attack_wait[1] = {
#include "data_inc/D_L01_002AC8F0.inc"
};

Alert_Config lvl01_tank_alert[1] = {
#include "data_inc/D_L01_002AC8F8.inc"
};

AlertIdleConfig lvl01_tank_idle[1] = {
#include "data_inc/D_L01_002AC928.inc"
};

EnemyPatrolConfig lvl01_tank_patrol[1] = {
#include "data_inc/D_L01_002AC930.inc"
};

AlertIdleConfig lvl01_tank_first_visit_idle[1] = {
#include "data_inc/D_L01_002AC950.inc"
};

EnemyPatrolConfig lvl01_tank_first_visit_patrol[1] = {
#include "data_inc/D_L01_002AC958.inc"
};

HypnotizedConfig lvl01_tank_hypnotized[1] = {
#include "data_inc/D_L01_002AC978.inc"
};

NavigateParams lvl01_tank_patrol_navigation[1] = {
#include "data_inc/D_L01_002AC990.inc"
};

AlertSuspiciousConfig lvl01_tank_suspicious[1] = {
#include "data_inc/D_L01_002ACA20.inc"
};

BasicChaseConfigSlot lvl01_tank_chase[1] = {
#include "data_inc/D_L01_002ACA38.inc"
};

FireProjectileLOSConfig lvl01_tank_snipe[1] = {
#include "data_inc/D_L01_002ACA58.inc"
};

BasicFireProjectileConfig lvl01_tank_attack[1] = {
#include "data_inc/D_L01_002ACAA0.inc"
};

AlertNoticeConfig lvl01_tank_notice[1] = {
#include "data_inc/D_L01_002ACAB8.inc"
};

MoveToValidFirePosLOSConfig lvl01_tank_move_to_fire_position[1] = {
#include "data_inc/D_L01_002ACAC8.inc"
};

ReallyBasicGetHitConfig lvl01_tank_get_hit[1] = {
#include "data_inc/D_L01_002ACAF0.inc"
};

ReallyBasicDeathConfig lvl01_tank_death[1] = {
#include "data_inc/D_L01_002ACB00.inc"
};

TangleVineTrapConfig lvl01_tank_vine_trap[1] = {0}; /* D_L01_002ACB08 */

AlertDefensiveConfig lvl01_tank_defensive[1] = {
#include "data_inc/D_L01_002ACB10.inc"
};

EnemyTakeDownConfig lvl01_tank_take_down[1] = {
#include "data_inc/D_L01_002ACB20.inc"
};

StateAnimation lvl01_tank_controller_wait[1] = {
#include "data_inc/D_L01_002ACB30.inc"
};

ConditionalMeleeConfig lvl01_tank_melee[1] = {
#include "data_inc/D_L01_002ACB38.inc"
};

KnucklesKnockbackConfig lvl01_tank_knuckles_knockback[1] = {
#include "data_inc/D_L01_002ACB60.inc"
};

RewardInfo lvl01_tank_reward_info[2] = {
#include "data_inc/D_L01_002ACBD0.inc"
};

/* Where a cuff link bomb sticks to the tank. */
CuffLinkBombConfig lvl01_tank_cuff_link_bomb[1] = {
#include "data_inc/D_L01_002ACBF0.inc"
};

f32 lvl01_tank_shot_times[2] = {
#include "data_inc/D_L01_002AF140.inc"
};

/* Speed by strength of the hit. */
f32 lvl01_tank_knockback_speeds[4] = {
#include "data_inc/D_L01_002AF148.inc"
};

/* Height by strength of the hit. */
f32 lvl01_tank_knockback_heights[4] = {
#include "data_inc/D_L01_002AF158.inc"
};

MobyTypeInfo Lvl01Tank_typeInfo[1] = {
#include "data_inc/Lvl01Tank_typeInfo.inc"
};
