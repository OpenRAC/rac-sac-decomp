MobyTypeInfo ArenaEnemyFallToDeath_typeInfo[1] = {
#include "data_inc/ArenaEnemyFallToDeath_typeInfo.inc"
};

MobyTypeInfo ArenaFailureTrigger_typeInfo[1] = {
#include "data_inc/ArenaFailureTrigger_typeInfo.inc"
};

MobyTypeInfo ArenaLizardThugHomingBeacon_typeInfo[1] = {
#include "data_inc/ArenaLizardThugHomingBeacon_typeInfo.inc"
};

MobyTypeInfo ArenaLizardThugShot_typeInfo[1] = {
#include "data_inc/ArenaLizardThugShot_typeInfo.inc"
};

MobyTypeInfo ArenaMaceGladiatorConcrete_typeInfo[1] = {
#include "data_inc/ArenaMaceGladiatorConcrete_typeInfo.inc"
};

MobyTypeInfo ArenaMolotovManager_typeInfo[1] = {
#include "data_inc/ArenaMolotovManager_typeInfo.inc"
};

MobyTypeInfo ArenaReaperSpike_typeInfo[1] = {
#include "data_inc/ArenaReaperSpike_typeInfo.inc"
};

MobyTypeInfo ArenaSpiderbotShot_typeInfo[1] = {
#include "data_inc/ArenaSpiderbotShot_typeInfo.inc"
};

MobyTypeInfo ArenaTeleportTrap_typeInfo[1] = {
#include "data_inc/ArenaTeleportTrap_typeInfo.inc"
};

MobyTypeInfo ArenaWave_typeInfo[1] = {
#include "data_inc/ArenaWave_typeInfo.inc"
};

MobyTypeInfo ArenaWeightDispenser_typeInfo[1] = {
#include "data_inc/ArenaWeightDispenser_typeInfo.inc"
};

/* Level, challenge and time of the arena. */
ArenaState arena_state[1] = {
#include "data_inc/D_L01_002541B8.inc"
};

/* Texts and flags of each arena. */
ArenaLevel arena_levels[5] = {
#include "data_inc/D_L01_00254200.inc"
};

/* Eight challenges for each arena; a negative number ends the row. */
ArenaChallenge arena_challenge_table[40] = {
#include "data_inc/D_L01_002542A0.inc"
};

s32 arena_round_total[1] = {0}; /* D_L01_00254A20 */

/* Rounds started so far. */
s32 arena_round[1] = {0}; /* D_L01_00254A24 */

/* Message that names the reward. */
char arena_reward_text[256] = {0}; /* D_L01_00254A28 */

/* Set when a challenge begins. */
u8 arena_challenge_begun[1] = {0}; /* D_L01_00254B28 */

/* Set by the exit of the reward message. */
u8 arena_reward_prompt_closed[3] = {0}; /* D_L01_00254B29 */

/* Sum of the weights of all enemies of the challenge. */
u32 arena_enemy_weight_total[1] = {0}; /* D_L01_00254B2C */

/* Enemies of each kind in the challenge. */
u32 arena_enemy_counts[44] = {0}; /* D_L01_00254B30 */

/* Enemies of each kind that were beaten. */
u32 arena_enemy_kills[44] = {0}; /* D_L01_00254BE0 */

/* Experience left for the enemies of each kind. */
s32 arena_enemy_experience_left[44] = {0}; /* D_L01_00254C90 */

/* Bolts left for the enemies of each kind. */
s32 arena_enemy_bolts_left[44] = {0}; /* D_L01_00254D40 */

/* Storage of the items of the arena menu. */
u8 arena_menu_buffer[4096] = {0}; /* D_L01_00267338 */

char arena_woohoo_hint[24] = {
#include "data_inc/D_L01_002939E8.inc"
};

/* Jump table of a switch. */
u32 switch_arena_default_update_state[16] = {
#include "data_inc/D_L01_00293A00.inc"
};

/* Jump table of a switch. */
u32 switch_arena_default_update_state_2[8] = {
#include "data_inc/D_L01_00293A40.inc"
};

/* Jump table of a switch. */
u32 switch_arena_get_remaped_level_id[24] = {
#include "data_inc/D_L01_00293A60.inc"
};

/* Jump table of a switch. */
u32 switch_arena_is_challenge_level[24] = {
#include "data_inc/D_L01_00293AC0.inc"
};

/* Jump table of a switch. */
u32 switch_arena_scale_reward[8] = {
#include "data_inc/D_L01_00293B20.inc"
};

/* Jump table of a switch. */
u32 D_L01_00293B40[10] = {
#include "data_inc/D_L01_00293B40.inc"
};

char arena_champion_suffix[16] = {
#include "data_inc/D_L01_00293B68.inc"
};

ArenaEnemyKinds arena_enemy_kinds[1] = {
#include "data_inc/D_L01_002944D8.inc"
};

char arena_redo_suffix[16] = {
#include "data_inc/D_L01_002A0240.inc"
};

u8 arena_failure_trigger_active[4] = {0}; /* D_L03_00294A9C */

s32 lizard_thug_beacon_flash_system[1] = {
#include "data_inc/D_L03_00294BC0.inc"
};

s32 lizard_thug_beacon_alert_system[1] = {
#include "data_inc/D_L03_00294BC4.inc"
};

FLASH_EmitterConfig lizard_thug_beacon_flash[1] = {
#include "data_inc/D_L03_00294BC8.inc"
};

FLASH_EmitterConfig lizard_thug_beacon_alert_flash[1] = {
#include "data_inc/D_L03_00294C10.inc"
};

s32 lizard_thug_beacon_laser_system[2] = {
#include "data_inc/D_L03_00294C58.inc"
};

DataAddress arena_lizard_thug_shot_first[1] = {0}; /* D_L03_00294C6C */

DataAddress arena_lizard_thug_shot_end[1] = {0}; /* D_L03_00294C70 */

RIBBON_LinearSettings mace_gladiator_concrete_trail[1] = {
#include "data_inc/D_L03_00294D30.inc"
};

s32 mace_gladiator_concrete_debris_system[2] = {
#include "data_inc/D_L03_00294D58.inc"
};

DEBRIS_ConfigSlot mace_gladiator_concrete_explosion[1] = {
#include "data_inc/D_L03_00294D60.inc"
};

DEBRIS_Config mace_gladiator_concrete_spawn_debris[1] = {
#include "data_inc/D_L03_00294D98.inc"
};

DataAddress arena_reaper_spike_first[1] = {0}; /* D_L03_002950CC */

DataAddress arena_reaper_spike_end[1] = {0}; /* D_L03_002950D0 */

RIBBON_LinearSettings reaper_spike_trail[1] = {
#include "data_inc/D_L03_002950D8.inc"
};

DataAddress arena_spider_bot_shot_first[1] = {0}; /* D_L03_002951BC */

DataAddress arena_spider_bot_shot_end[1] = {0}; /* D_L03_002951C0 */

s32 spider_bot_shot_smoke_system[1] = {
#include "data_inc/D_L03_002951C4.inc"
};

/* Counts down to the next reminder while the arena waits for the last enemies. */
s32 arena_wait_reminder_timer[2] = {
#include "data_inc/D_L03_00297748.inc"
};

char arena_enemy_fall_to_death_class_name[24] = {
#include "data_inc/D_L03_002CFE80.inc"
};

char arena_failure_trigger_class_name[24] = {
#include "data_inc/D_L03_002CFF00.inc"
};

char arena_lizard_thug_homing_beacon_class_name[32] = {
#include "data_inc/D_L03_002D0198.inc"
};

char arena_lizard_thug_shot_class_name[24] = {
#include "data_inc/D_L03_002D0220.inc"
};

char arena_mace_gladiator_concrete_class_name[32] = {
#include "data_inc/D_L03_002D0398.inc"
};

char arena_molotov_manager_class_name[24] = {
#include "data_inc/D_L03_002D0550.inc"
};

VectorSlot arena_molotov_trigger_default_size[1] = {
#include "data_inc/D_L03_002D05D0.inc"
};

char arena_reaper_spike_class_name[24] = {
#include "data_inc/D_L03_002D06E8.inc"
};

char arena_spiderbot_shot_class_name[24] = {
#include "data_inc/D_L03_002D0810.inc"
};

char arena_teleport_trap_class_name[24] = {
#include "data_inc/D_L03_002D0890.inc"
};

/* Jump table of a switch. */
u32 switch_arena_teleport_trap_update[6] = {
#include "data_inc/D_L03_002D0910.inc"
};

char arena_wave_class_name[16] = {
#include "data_inc/D_L03_002D0A08.inc"
};

/* Jump table of a switch. */
u32 switch_arena_enter_prison_update[8] = {
#include "data_inc/D_L03_002D3A70.inc"
};

/* Jump table of a switch. */
u32 switch_arena_enter_cafeteria_update[8] = {
#include "data_inc/D_L03_002D3A90.inc"
};

/* Jump table of a switch. */
u32 switch_arena_enter_yard_update[8] = {
#include "data_inc/D_L03_002D3AB0.inc"
};

/* Jump table of a switch. */
u32 switch_arena_enter_shower_update[8] = {
#include "data_inc/D_L03_002D3AD0.inc"
};

/* Jump table of a switch. */
u32 switch_arena_fire_projectile_change_substate[8] = {
#include "data_inc/D_L03_002D3AF0.inc"
};

/* Jump table of a switch. */
u32 switch_arena_fire_projectile_update[8] = {
#include "data_inc/D_L03_002D3B10.inc"
};

/* Jump table of a switch. */
u32 switch_arena_rush_attack_update[6] = {
#include "data_inc/D_L03_002D3B30.inc"
};

char arena_wave_pvars_name[16] = {
#include "data_inc/D_L03_002D4090.inc"
};

char arena_failure_trigger_pvars_name[32] = {
#include "data_inc/D_L03_002D40A0.inc"
};

char arena_enemy_fall_to_death_pvars_name[32] = {
#include "data_inc/D_L03_002D4718.inc"
};

char arena_molotov_manager_pvars_name[32] = {
#include "data_inc/D_L03_002D48E8.inc"
};

DustyLaserConfig arena_lizard_thug_homing_beacon_laser[1] = {
#include "data_inc/D_L03_002D4D28.inc"
};

/* Name hashes of the sounds. */
u32 arena_lizard_thug_homing_beacon_sounds[4] = {
#include "data_inc/D_L03_002D4D50.inc"
};

/* By stage of the charge. */
f32 arena_lizard_thug_shot_turn_stiffness[2] = {
#include "data_inc/D_L03_002D4D60.inc"
};

/* By stage of the charge. */
f32 arena_lizard_thug_shot_turn_damping[2] = {
#include "data_inc/D_L03_002D4D68.inc"
};

/* Name hashes of the sounds. */
u32 arena_lizard_thug_shot_sounds[2] = {
#include "data_inc/D_L03_002D4DB0.inc"
};

SpringParamsSlot arena_reaper_spike_turn_spring[1] = {
#include "data_inc/D_L03_002D59B8.inc"
};

/* Name hashes of the sounds. */
u32 arena_reaper_spike_sounds[4] = {
#include "data_inc/D_L03_002D59C8.inc"
};

SmokeConfig arena_spider_bot_shot_smoke[1] = {
#include "data_inc/D_L03_002D5F88.inc"
};

/* Name hashes of the sounds. */
u32 arena_spider_bot_shot_sounds[2] = {
#include "data_inc/D_L03_002D5FC8.inc"
};

char arena_teleport_trap_pvars_name[24] = {
#include "data_inc/D_L03_002D5FD0.inc"
};

TeleportConfig arena_teleport_trap_config[1] = {
#include "data_inc/D_L03_002D5FE8.inc"
};

f32 arena_ledge_grab_wall_distances[6] = {
#include "data_inc/D_L03_002D8BC0.inc"
};

/* The length of a time warp. */
s32 arena_slow_motion_warp_frames[2] = {
#include "data_inc/D_L03_002D8FF8.inc"
};

/* How an enemy turns to its place. */
SpringParamsSlot arena_enter_cafeteria_turn_spring[1] = {
#include "data_inc/D_L03_002D9000.inc"
};

/* The two colors that a stunned enemy blinks in. */
u32 arena_stun_colors[2] = {
#include "data_inc/D_L03_002D9010.inc"
};

u32 D_L14_002D0738[2] = {0}; /* D_L14_002D0738 */

char arena_weight_dispenser_class_name[24] = {
#include "data_inc/D_L14_002D0928.inc"
};

char arena_weight_dispenser_pvars_name[32] = {
#include "data_inc/D_L14_002D61B8.inc"
};

VirtualEntry _vt$10ArenaDeath[15] = {
#include "data_inc/_vt$10ArenaDeath.inc"
};

VirtualEntry _vt$10ArenaEnter[13] = {
#include "data_inc/_vt$10ArenaEnter.inc"
};

VirtualEntry _vt$10ArenaMelee[14] = {
#include "data_inc/_vt$10ArenaMelee.inc"
};

VirtualEntry _vt$10ArenaSwarm[13] = {
#include "data_inc/_vt$10ArenaSwarm.inc"
};

VirtualEntry _vt$11ArenaGetHit[13] = {
#include "data_inc/_vt$11ArenaGetHit.inc"
};

VirtualEntry _vt$11ArenaPorked[14] = {
#include "data_inc/_vt$11ArenaPorked.inc"
};

VirtualEntry _vt$11ArenaPursue[13] = {
#include "data_inc/_vt$11ArenaPursue.inc"
};

VirtualEntry _vt$12ArenaRetreat[14] = {
#include "data_inc/_vt$12ArenaRetreat.inc"
};

VirtualEntry _vt$13ArenaBehavior[13] = {
#include "data_inc/_vt$13ArenaBehavior.inc"
};

VirtualEntry _vt$13ArenaPlayAnim[13] = {
#include "data_inc/_vt$13ArenaPlayAnim.inc"
};

VirtualEntry _vt$14ArenaEnterYard[13] = {
#include "data_inc/_vt$14ArenaEnterYard.inc"
};

VirtualEntry _vt$15ArenaPathFollow[13] = {
#include "data_inc/_vt$15ArenaPathFollow.inc"
};

VirtualEntry _vt$15ArenaRushAttack[13] = {
#include "data_inc/_vt$15ArenaRushAttack.inc"
};

VirtualEntry _vt$16ArenaEnterPrison[13] = {
#include "data_inc/_vt$16ArenaEnterPrison.inc"
};

VirtualEntry _vt$16ArenaEnterShower[13] = {
#include "data_inc/_vt$16ArenaEnterShower.inc"
};

VirtualEntry _vt$16ArenaWindUpMelee[14] = {
#include "data_inc/_vt$16ArenaWindUpMelee.inc"
};

VirtualEntry _vt$17ArenaMoveAndFight[13] = {
#include "data_inc/_vt$17ArenaMoveAndFight.inc"
};

VirtualEntry _vt$19ArenaAmoeboidPorked[14] = {
#include "data_inc/_vt$19ArenaAmoeboidPorked.inc"
};

VirtualEntry _vt$19ArenaEnterCafeteria[13] = {
#include "data_inc/_vt$19ArenaEnterCafeteria.inc"
};

VirtualEntry _vt$19ArenaFireProjectile[18] = {
#include "data_inc/_vt$19ArenaFireProjectile.inc"
};

VirtualEntry _vt$19ArenaMeleeEtiquette[13] = {
#include "data_inc/_vt$19ArenaMeleeEtiquette.inc"
};

VirtualEntry _vt$20ArenaAmoeboidContent[9] = {
#include "data_inc/_vt$20ArenaAmoeboidContent.inc"
};

VirtualEntry _vt$20ArenaTyranoidContent[9] = {
#include "data_inc/_vt$20ArenaTyranoidContent.inc"
};

VirtualEntry _vt$21ArenaSpiderBotContent[9] = {
#include "data_inc/_vt$21ArenaSpiderBotContent.inc"
};

VirtualEntry _vt$22ArenaLizardThugContent[9] = {
#include "data_inc/_vt$22ArenaLizardThugContent.inc"
};

VirtualEntry _vt$23ArenaReaperBeastContent[9] = {
#include "data_inc/_vt$23ArenaReaperBeastContent.inc"
};

VirtualEntry _vt$23ArenaReaperSpikeContent[4] = {
#include "data_inc/_vt$23ArenaReaperSpikeContent.inc"
};

VirtualEntry _vt$25ArenaAmoeboidSmallContent[9] = {
#include "data_inc/_vt$25ArenaAmoeboidSmallContent.inc"
};

VirtualEntry _vt$25ArenaMaceGladiatorContent[9] = {
#include "data_inc/_vt$25ArenaMaceGladiatorContent.inc"
};

VirtualEntry _vt$25ArenaSpiderbotShotContent[4] = {
#include "data_inc/_vt$25ArenaSpiderbotShotContent.inc"
};

VirtualEntry _vt$26ArenaLizardThugShotContent[4] = {
#include "data_inc/_vt$26ArenaLizardThugShotContent.inc"
};

VirtualEntry _vt$27ArenaMolotovCocktailContent[4] = {
#include "data_inc/_vt$27ArenaMolotovCocktailContent.inc"
};

VirtualEntry _vt$34ArenaLizardThugHomingBeaconContent[4] = {
#include "data_inc/_vt$34ArenaLizardThugHomingBeaconContent.inc"
};

VirtualEntry _vt$9ArenaFall[13] = {
#include "data_inc/_vt$9ArenaFall.inc"
};

VirtualEntry _vt$9ArenaStun[13] = {
#include "data_inc/_vt$9ArenaStun.inc"
};

MobyFlameConfigSlot g_arenaMine_mobyFlameConfig[1] = {
#include "data_inc/g_arenaMine_mobyFlameConfig.inc"
};
