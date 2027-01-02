/* Room for the data of the largest state, worked out once. */
s32 doppleganger_state_data_size[1] = {0}; /* D_L19_0027769C */

f32 doppleganger_scale[1] = {
#include "data_inc/D_L19_002776A0.inc"
};

char doppleganger_class_name[16] = {
#include "data_inc/D_L19_002B5580.inc"
};

char doppleganger_infiltrate_help[32] = {
#include "data_inc/D_L19_002B55F8.inc"
};

char doppleganger_pvars_name[24] = {
#include "data_inc/D_L19_002BA4B8.inc"
};

/* Eye point of the line of sight test before the doppleganger fires. */
VectorSlot doppleganger_fire_sight_offset[1] = {
#include "data_inc/D_L19_002BA4D0.inc"
};

u32 doppleganger_sounds[2] = {
#include "data_inc/D_L19_002BA4E0.inc"
};

/* Animation of a doppleganger held by a tangle vine. */
TangleVineTrapConfig doppleganger_vine_trap[1] = {0}; /* D_L19_002BA4E8 */

HypnotizedConfig doppleganger_hypnotized[1] = {
#include "data_inc/D_L19_002BA4F0.inc"
};

/* Where a cufflink bomb sits on the doppleganger. */
CuffLinkBombConfig doppleganger_cuff_link_bomb[1] = {
#include "data_inc/D_L19_002BA508.inc"
};

/* Speeds and springs of the walking doppleganger. */
NavigateParams doppleganger_walk_navigation[1] = {
#include "data_inc/D_L19_002BA528.inc"
};

/* Speeds and springs of the running doppleganger. */
NavigateParams doppleganger_run_navigation[1] = {
#include "data_inc/D_L19_002BA558.inc"
};

PlayAnimTurnConfig doppleganger_disguised_idle[1] = {
#include "data_inc/D_L19_002BA588.inc"
};

PlayAnimTurnConfig doppleganger_fall_apart[1] = {
#include "data_inc/D_L19_002BA5A0.inc"
};

PlayAnimTurnConfig doppleganger_revealed_idle[1] = {
#include "data_inc/D_L19_002BA5B8.inc"
};

PlayAnimTurnConfig doppleganger_go_reveal[1] = {
#include "data_inc/D_L19_002BA5D0.inc"
};

PlayAnimTurnConfig doppleganger_go_disguise[1] = {
#include "data_inc/D_L19_002BA5E8.inc"
};

PatrolConfig doppleganger_disguised_patrol[1] = {
#include "data_inc/D_L19_002BA600.inc"
};

PatrolConfig doppleganger_revealed_patrol[1] = {
#include "data_inc/D_L19_002BA610.inc"
};

ReturnHomeConfig doppleganger_revealed_return[1] = {
#include "data_inc/D_L19_002BA620.inc"
};

ReturnHomeConfig doppleganger_disguised_return[1] = {
#include "data_inc/D_L19_002BA630.inc"
};

RespawnConfig doppleganger_disguised_respawn[1] = {
#include "data_inc/D_L19_002BA640.inc"
};

RespawnConfig doppleganger_revealed_respawn[1] = {
#include "data_inc/D_L19_002BA650.inc"
};

ConditionalMeleeConfig doppleganger_melee[1] = {
#include "data_inc/D_L19_002BA660.inc"
};

BasicChaseConfigSlot doppleganger_chase[1] = {
#include "data_inc/D_L19_002BA688.inc"
};

FireProjectileWithTurnConfig doppleganger_fire_laser[1] = {
#include "data_inc/D_L19_002BA6A8.inc"
};

FireProjectileWithTurnConfig doppleganger_fire_bomb[1] = {
#include "data_inc/D_L19_002BA6F8.inc"
};

ReallyBasicGetHitConfig doppleganger_disguised_get_hit[1] = {
#include "data_inc/D_L19_002BA748.inc"
};

ReallyBasicGetHitConfig doppleganger_revealed_get_hit[1] = {
#include "data_inc/D_L19_002BA758.inc"
};

BasicGetHitConfig doppleganger_major_hit[1] = {
#include "data_inc/D_L19_002BA768.inc"
};

u32 doppleganger_death_animation[2] = {
#include "data_inc/D_L19_002BA780.inc"
};

KnucklesKnockbackConfig doppleganger_knuckles_knockback[1] = {
#include "data_inc/D_L19_002BA788.inc"
};

/* Speeds along the ground after a hit, by its strength. */
f32 doppleganger_hit_speeds[4] = {
#include "data_inc/D_L19_002BA7B0.inc"
};

/* Upward speeds after a hit, by its strength. */
f32 doppleganger_hit_heights[4] = {
#include "data_inc/D_L19_002BA7C0.inc"
};

/* Animations of a doppleganger thrown by a hit. */
LaunchAnims doppleganger_launch_animations[2] = {
#include "data_inc/D_L19_002BA7D0.inc"
};

/* Sight and hearing of the doppleganger. */
Alert_Config doppleganger_alert[1] = {
#include "data_inc/D_L19_002BA7D8.inc"
};

EnemyTakeDownConfig doppleganger_disguised_take_down[1] = {
#include "data_inc/D_L19_002BA808.inc"
};

EnemyTakeDownConfig doppleganger_revealed_take_down[1] = {
#include "data_inc/D_L19_002BA818.inc"
};

RewardInfo doppleganger_reward_info[2] = {
#include "data_inc/D_L19_002BA828.inc"
};

/* Moments of the firing animation at which a shot leaves. */
f32 doppleganger_laser_shot_times[2] = {
#include "data_inc/D_L19_002BD748.inc"
};

/* Moments of the firing animation at which a bomb leaves. */
f32 doppleganger_bomb_shot_times[2] = {
#include "data_inc/D_L19_002BD750.inc"
};

/* Speeds of the knockback by the knuckles, by strength of the hit. */
f32 doppleganger_knuckles_speeds[4] = {
#include "data_inc/D_L19_002BD758.inc"
};

f32 doppleganger_knuckles_knockback_heights[4] = {
#include "data_inc/D_L19_002BD768.inc"
};

MobyTypeInfo Doppleganger_typeInfo[1] = {
#include "data_inc/Doppleganger_typeInfo.inc"
};

VirtualEntry _vt$18Doppleganger_Chase[16] = {
#include "data_inc/_vt$18Doppleganger_Chase.inc"
};

VirtualEntry _vt$18Doppleganger_Death[16] = {
#include "data_inc/_vt$18Doppleganger_Death.inc"
};

VirtualEntry _vt$18Doppleganger_Melee[17] = {
#include "data_inc/_vt$18Doppleganger_Melee.inc"
};

VirtualEntry _vt$19DopplegangerContent[7] = {
#include "data_inc/_vt$19DopplegangerContent.inc"
};

VirtualEntry _vt$19Doppleganger_Attack[16] = {
#include "data_inc/_vt$19Doppleganger_Attack.inc"
};

VirtualEntry _vt$19Doppleganger_Patrol[16] = {
#include "data_inc/_vt$19Doppleganger_Patrol.inc"
};

VirtualEntry _vt$20Doppleganger_Respawn[16] = {
#include "data_inc/_vt$20Doppleganger_Respawn.inc"
};

VirtualEntry _vt$21Doppleganger_FireBomb[20] = {
#include "data_inc/_vt$21Doppleganger_FireBomb.inc"
};

VirtualEntry _vt$21Doppleganger_GoReveal[16] = {
#include "data_inc/_vt$21Doppleganger_GoReveal.inc"
};

VirtualEntry _vt$21Doppleganger_Knuckles[17] = {
#include "data_inc/_vt$21Doppleganger_Knuckles.inc"
};

VirtualEntry _vt$22Doppleganger_FallApart[16] = {
#include "data_inc/_vt$22Doppleganger_FallApart.inc"
};

VirtualEntry _vt$22Doppleganger_FireLaser[20] = {
#include "data_inc/_vt$22Doppleganger_FireLaser.inc"
};

VirtualEntry _vt$23Doppleganger_GoDisguise[16] = {
#include "data_inc/_vt$23Doppleganger_GoDisguise.inc"
};

VirtualEntry _vt$23Doppleganger_ReturnHome[16] = {
#include "data_inc/_vt$23Doppleganger_ReturnHome.inc"
};

VirtualEntry _vt$23Doppleganger_Suspicious[16] = {
#include "data_inc/_vt$23Doppleganger_Suspicious.inc"
};

VirtualEntry _vt$24Doppleganger_GetHitMajor[17] = {
#include "data_inc/_vt$24Doppleganger_GetHitMajor.inc"
};

VirtualEntry _vt$24Doppleganger_GetHitMinor[16] = {
#include "data_inc/_vt$24Doppleganger_GetHitMinor.inc"
};

VirtualEntry _vt$25DopplegangerMortarContent[4] = {
#include "data_inc/_vt$25DopplegangerMortarContent.inc"
};

VirtualEntry _vt$25Doppleganger_RevealedIdle[16] = {
#include "data_inc/_vt$25Doppleganger_RevealedIdle.inc"
};

VirtualEntry _vt$26Doppleganger_CapturedClank[16] = {
#include "data_inc/_vt$26Doppleganger_CapturedClank.inc"
};

VirtualEntry _vt$26Doppleganger_DisguisedIdle[16] = {
#include "data_inc/_vt$26Doppleganger_DisguisedIdle.inc"
};

VirtualEntry _vt$27Doppleganger_TangleVineTrap[17] = {
#include "data_inc/_vt$27Doppleganger_TangleVineTrap.inc"
};

VirtualEntry _vt$29Doppleganger_RevealedTakeDown[17] = {
#include "data_inc/_vt$29Doppleganger_RevealedTakeDown.inc"
};

VirtualEntry _vt$30Doppleganger_DisguisedTakeDown[17] = {
#include "data_inc/_vt$30Doppleganger_DisguisedTakeDown.inc"
};
