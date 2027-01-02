s32 static_midge_spark_system[1] = {
#include "data_inc/D_L19_00278C04.inc"
};

/* Room for the data of the largest state, worked out once. */
s32 static_midge_state_data_size[1] = {0}; /* D_L19_00278C08 */

s32 static_midge_dust_system[1] = {
#include "data_inc/D_L19_00278C0C.inc"
};

DUST_SphereEmitter static_midge_ball_dust_emitter[1] = {
#include "data_inc/D_L19_00278C10.inc"
};

/* Sparks of the charged ball; their color changes with every use. */
SPARK_Config static_midge_ball_sparks[1] = {
#include "data_inc/D_L19_00278C30.inc"
};

Electric_Config static_midge_shock_arcs[1] = {
#include "data_inc/D_L19_00278C58.inc"
};

s32 static_midge_stomp_streak_system[1] = {
#include "data_inc/D_L19_00278C9C.inc"
};

STREAK_ConfigSlot static_midge_stomp_streaks[1] = {
#include "data_inc/D_L19_00278CA0.inc"
};

STREAK_SphereEmitter static_midge_stomp_emitter[1] = {
#include "data_inc/D_L19_00278CD0.inc"
};

char static_midge_class_name[16] = {
#include "data_inc/D_L19_002B8018.inc"
};

char static_midge_pvars_name[24] = {
#include "data_inc/D_L19_002BB090.inc"
};

u32 static_midge_sounds[2] = {
#include "data_inc/D_L19_002BC410.inc"
};

/* Seconds between two electric attacks, by difficulty. */
f32 static_midge_attack_cooldowns[4] = {
#include "data_inc/D_L19_002BC418.inc"
};

/* Place of the electric ball on the midge. */
Vec3 static_midge_ball_offset[1] = {
#include "data_inc/D_L19_002BC428.inc"
};

f32 static_midge_stomp_speed[1] = {
#include "data_inc/D_L19_002BC434.inc"
};

/* Animations of the electric attack. */
StaticMidge_StaticConfig static_midge_static_attack[1] = {
#include "data_inc/D_L19_002BC438.inc"
};

/* Speeds and springs of the walking midge. */
NavigateParams static_midge_walk_navigation[1] = {
#include "data_inc/D_L19_002BC448.inc"
};

BasicChaseConfigSlot static_midge_stomp[1] = {
#include "data_inc/D_L19_002BC478.inc"
};

BasicChaseControlledConfig static_midge_alert_chase[1] = {
#include "data_inc/D_L19_002BC498.inc"
};

PlayAnimTurnConfig static_midge_celebrate[1] = {
#include "data_inc/D_L19_002BC4B0.inc"
};

BasicNavWanderConfig static_midge_wander[1] = {
#include "data_inc/D_L19_002BC4C8.inc"
};

/* Sight and hearing of the midge. */
Alert_Config static_midge_alert[1] = {
#include "data_inc/D_L19_002BC4E8.inc"
};

AlertIdleConfig static_midge_alert_idle[1] = {0}; /* D_L19_002BC518 */

/* Animation of a midge that plays while it is idle. */
AlertIdleConfig static_midge_personality_animation[1] = {
#include "data_inc/D_L19_002BC520.inc"
};

u32 static_midge_hack_animation[2] = {
#include "data_inc/D_L19_002BC528.inc"
};

AlertSuspiciousConfig static_midge_suspicious[1] = {
#include "data_inc/D_L19_002BC530.inc"
};

AlertDefensiveConfig static_midge_defensive[1] = {
#include "data_inc/D_L19_002BC548.inc"
};

EnemyTakeDownConfig static_midge_take_down[1] = {
#include "data_inc/D_L19_002BC558.inc"
};

ReallyBasicGetHitConfig static_midge_get_hit[1] = {
#include "data_inc/D_L19_002BC568.inc"
};

BasicKnockbackConfig static_midge_small_knockback[1] = {
#include "data_inc/D_L19_002BC578.inc"
};

KnucklesKnockbackConfig static_midge_knuckles_knockback[1] = {
#include "data_inc/D_L19_002BC5B0.inc"
};

BasicKnockbackConfig static_midge_big_knockback[1] = {
#include "data_inc/D_L19_002BC5D8.inc"
};

ReturnHomeConfig static_midge_return_home[1] = {
#include "data_inc/D_L19_002BC610.inc"
};

AnimatedMoveConfig static_midge_respawn[1] = {
#include "data_inc/D_L19_002BC620.inc"
};

u32 static_midge_death_animation[2] = {
#include "data_inc/D_L19_002BC628.inc"
};

/* Animation of a midge held by a tangle vine. */
TangleVineTrapConfig static_midge_vine_trap[1] = {0}; /* D_L19_002BC630 */

HypnotizedConfig static_midge_hypnotized[1] = {
#include "data_inc/D_L19_002BC638.inc"
};

ReallyBasicPlayAnimConfig static_midge_whistle_animation[1] = {
#include "data_inc/D_L19_002BC650.inc"
};

AnimatedMoveConfig static_midge_intro_path[1] = {
#include "data_inc/D_L19_002BC658.inc"
};

/* Where the idle electric arc begins at the bone. */
VectorSlot static_midge_arc_start_offset[1] = {
#include "data_inc/D_L19_002BC660.inc"
};

/* Where the idle electric arc ends on the body. */
VectorSlot static_midge_arc_end_offset[1] = {
#include "data_inc/D_L19_002BC670.inc"
};

DUST_Config static_midge_ball_dust[1] = {
#include "data_inc/D_L19_002BC680.inc"
};

/* The noise that enemies hear when the midge shocks. */
AudioEventParams static_midge_shock_noise[1] = {
#include "data_inc/D_L19_002BC6B8.inc"
};

/* The noise that enemies hear when the midge whistles. */
AudioEventParams static_midge_whistle_noise[1] = {
#include "data_inc/D_L19_002BC6D0.inc"
};

RewardInfo static_midge_reward_info[2] = {
#include "data_inc/D_L19_002BC6E8.inc"
};

/* Speeds along the ground after a hit, by its strength. */
f32 static_midge_knockback_speeds[4] = {
#include "data_inc/D_L19_002BD890.inc"
};

/* Upward speeds after a hit, by its strength. */
f32 static_midge_knockback_heights[4] = {
#include "data_inc/D_L19_002BD8A0.inc"
};

f32 static_midge_knuckles_knockback_speeds[4] = {
#include "data_inc/D_L19_002BD8B0.inc"
};

/* Upward speeds after a hit by the knuckles, by its strength. */
f32 static_midge_knuckles_heights[4] = {
#include "data_inc/D_L19_002BD8C0.inc"
};

NavigateParams static_midge_stomp_navigation[1] = {
#include "data_inc/D_L19_002BD8D0.inc"
};

NavigateParams static_midge_run_navigation[1] = {
#include "data_inc/D_L19_002BD900.inc"
};

/* Where a cufflink bomb sits on the midge. */
CuffLinkBombConfig static_midge_cuff_link_bomb[1] = {
#include "data_inc/D_L19_002BD930.inc"
};

char static_midge_form_name[16] = {
#include "data_inc/D_L20_0023DB90.inc"
};

char static_midge_bits_form_name[16] = {
#include "data_inc/D_L20_0023DCA8.inc"
};

MobyTypeInfo StaticMidge_typeInfo[1] = {
#include "data_inc/StaticMidge_typeInfo.inc"
};

/* Speed of the whistling animation. */
f32 _19StaticMidge_Whistle$animSpeed[1] = {
#include "data_inc/_19StaticMidge_Whistle$animSpeed.inc"
};

/* Moment of the whistling animation at which it stops. */
f32 _19StaticMidge_Whistle$stopAnimTime[1] = {
#include "data_inc/_19StaticMidge_Whistle$stopAnimTime.inc"
};

VirtualEntry _vt$16StaticMidge_Hack[17] = {
#include "data_inc/_vt$16StaticMidge_Hack.inc"
};

VirtualEntry _vt$17StaticMidge_Death[16] = {
#include "data_inc/_vt$17StaticMidge_Death.inc"
};

VirtualEntry _vt$17StaticMidge_Stomp[17] = {
#include "data_inc/_vt$17StaticMidge_Stomp.inc"
};

VirtualEntry _vt$18StaticMidge_Patrol[18] = {
#include "data_inc/_vt$18StaticMidge_Patrol.inc"
};

VirtualEntry _vt$18StaticMidge_Static[17] = {
#include "data_inc/_vt$18StaticMidge_Static.inc"
};

VirtualEntry _vt$18StaticMidge_Wander[16] = {
#include "data_inc/_vt$18StaticMidge_Wander.inc"
};

VirtualEntry _vt$19StaticMidge_Respawn[16] = {
#include "data_inc/_vt$19StaticMidge_Respawn.inc"
};

VirtualEntry _vt$19StaticMidge_Whistle[17] = {
#include "data_inc/_vt$19StaticMidge_Whistle.inc"
};

VirtualEntry _vt$20StaticMidge_TakeDown[17] = {
#include "data_inc/_vt$20StaticMidge_TakeDown.inc"
};

VirtualEntry _vt$21StaticMidge_Celebrate[16] = {
#include "data_inc/_vt$21StaticMidge_Celebrate.inc"
};

VirtualEntry _vt$21StaticMidge_Defensive[16] = {
#include "data_inc/_vt$21StaticMidge_Defensive.inc"
};

VirtualEntry _vt$21StaticMidge_IntroPath[16] = {
#include "data_inc/_vt$21StaticMidge_IntroPath.inc"
};

VirtualEntry _vt$22StaticMidge_AlertChase[16] = {
#include "data_inc/_vt$22StaticMidge_AlertChase.inc"
};

VirtualEntry _vt$22StaticMidge_ReturnHome[16] = {
#include "data_inc/_vt$22StaticMidge_ReturnHome.inc"
};

VirtualEntry _vt$22StaticMidge_Suspicious[16] = {
#include "data_inc/_vt$22StaticMidge_Suspicious.inc"
};

VirtualEntry _vt$25StaticMidge_CapturedClank[16] = {
#include "data_inc/_vt$25StaticMidge_CapturedClank.inc"
};

VirtualEntry _vt$26StaticMidge_FallIntoCombat[16] = {
#include "data_inc/_vt$26StaticMidge_FallIntoCombat.inc"
};

VirtualEntry _vt$26StaticMidge_TangleVineTrap[17] = {
#include "data_inc/_vt$26StaticMidge_TangleVineTrap.inc"
};

VirtualEntry _vt$27StaticMidge_IdlePersonality[17] = {
#include "data_inc/_vt$27StaticMidge_IdlePersonality.inc"
};

VirtualEntry _vt$29StaticMidge_KnucklesKnockback[17] = {
#include "data_inc/_vt$29StaticMidge_KnucklesKnockback.inc"
};
