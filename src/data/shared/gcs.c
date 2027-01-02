GCSPAR_StreckEmitterConfig gcs_speck_emitter_config[1] = {
#include "data_inc/D_L24_00221620.inc"
};

/* Set by the dialog at the end, cleared when the save is requested. */
u8 gcs_endgame_autosave_wanted[1] = {0}; /* D_L24_0022164C */

u8 gcs_endgame_dialog_shown[3] = {0}; /* D_L24_0022164D */

/* Texts that waves of letters spell out. */
GcsTextLine gcs_wave_texts[113] = {
#include "data_inc/D_L24_00222050.inc"
};

u8 gcs_text_tables_ready[1] = {0}; /* D_L24_00223C90 */

s32 gcs_asteroid_fire_smoke_system[1] = {
#include "data_inc/D_L24_00223D1C.inc"
};

/* Shows the sphere of a bomb. */
u8 gcs_enemy_bomb_debug_draw[8] = {0}; /* D_L24_00223D20 */

GcsBulletGun gcs_enemy_bullet_guns[3] = {
#include "data_inc/D_L24_00223D28.inc"
};

GcsBoltGun gcs_enemy_bolt_guns[2] = {
#include "data_inc/D_L24_00223E60.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_0[1] = {
#include "data_inc/D_L24_00224F48.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_1[1] = {
#include "data_inc/D_L24_00225088.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_2[1] = {
#include "data_inc/D_L24_002251C8.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_3[1] = {
#include "data_inc/D_L24_00225308.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_4[1] = {
#include "data_inc/D_L24_00225448.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_5[1] = {
#include "data_inc/D_L24_00225588.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_6[1] = {
#include "data_inc/D_L24_002256C8.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_7[1] = {
#include "data_inc/D_L24_00225808.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_8[1] = {
#include "data_inc/D_L24_00225948.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_9[1] = {
#include "data_inc/D_L24_00225A88.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_10[1] = {
#include "data_inc/D_L24_00225BC8.inc"
};

GCS_FIRECRACKER_SortedConfig gcs_firecracker_sorted_11[1] = {
#include "data_inc/D_L24_00225D08.inc"
};

GCS_FIRECRACKER_NoSmokeConfig gcs_firecracker_no_smoke_0[1] = {
#include "data_inc/D_L24_00225E48.inc"
};

GCS_FIRECRACKER_SplashConfig gcs_firecracker_splash_0[1] = {
#include "data_inc/D_L24_00225F60.inc"
};

GCS_FIRECRACKER_SplashConfig gcs_firecracker_splash_1[1] = {
#include "data_inc/D_L24_00226038.inc"
};

GCS_FIRECRACKER_SplashConfig gcs_firecracker_splash_2[1] = {
#include "data_inc/D_L24_00226110.inc"
};

GCS_FIRECRACKER_SortedTrailConfig gcs_firecracker_trail_0[1] = {
#include "data_inc/D_L24_002261E8.inc"
};

GCS_FIRECRACKER_SortedTrailConfig gcs_firecracker_trail_1[1] = {
#include "data_inc/D_L24_00226338.inc"
};

GCS_FIRECRACKER_SortedTrailConfig gcs_firecracker_trail_2[1] = {
#include "data_inc/D_L24_00226488.inc"
};

GCS_FIRECRACKER_SortedTrailConfig gcs_firecracker_trail_3[1] = {
#include "data_inc/D_L24_002265D8.inc"
};

GCS_FIRECRACKER_SortedTrailConfig gcs_firecracker_trail_4[1] = {
#include "data_inc/D_L24_00226728.inc"
};

GCS_FIRECRACKER_SortedTrailConfig gcs_firecracker_trail_5[1] = {
#include "data_inc/D_L24_00226878.inc"
};

GCS_FIRECRACKER_SortedTrailConfig gcs_firecracker_trail_6[1] = {
#include "data_inc/D_L24_002269C8.inc"
};

f32 gcs_player_missile_model_scale[1] = {
#include "data_inc/D_L24_00226B18.inc"
};

GcsSpawnVolume gcsmini_spawn_volume[1] = {
#include "data_inc/D_L24_00227298.inc"
};

GCSENEMY_EmitterSlot gcsmini_emitter[1] = {
#include "data_inc/D_L24_002272B8.inc"
};

GcsSpawnVolume gcsmini_launched_spawn_volume[1] = {
#include "data_inc/D_L24_002272C8.inc"
};

GCSENEMY_EmitterSlot gcsmini_launched_emitter[1] = {
#include "data_inc/D_L24_002272E8.inc"
};

GcsSpawnVolume gcsmaxi_spawn_volume[1] = {
#include "data_inc/D_L24_002272F8.inc"
};

GCSENEMY_EmitterSlot gcsmaxi_emitter[1] = {
#include "data_inc/D_L24_00227318.inc"
};

GcsSpawnVolume gcscorvette_spawn_volume[1] = {
#include "data_inc/D_L24_00227328.inc"
};

GCSENEMY_EmitterSlot gcscorvette_emitter[1] = {
#include "data_inc/D_L24_00227348.inc"
};

GcsSpawnVolume gcsbomber_spawn_volume[1] = {
#include "data_inc/D_L24_00227358.inc"
};

GCSENEMY_EmitterSlot gcsbomber_emitter[1] = {
#include "data_inc/D_L24_00227378.inc"
};

GcsSpawnVolume gcslancer_spawn_volume[1] = {
#include "data_inc/D_L24_00227388.inc"
};

GCSENEMY_EmitterSlot gcslancer_emitter[1] = {
#include "data_inc/D_L24_002273A8.inc"
};

GcsSpawnVolume gcspoppler_spawn_volume[1] = {
#include "data_inc/D_L24_002273B8.inc"
};

GCSENEMY_EmitterSlot gcspoppler_emitter[1] = {
#include "data_inc/D_L24_002273D8.inc"
};

GcsSpawnVolume gcstrawler_spawn_volume[1] = {
#include "data_inc/D_L24_002273E8.inc"
};

GCSENEMY_EmitterSlot gcstrawler_emitter[1] = {
#include "data_inc/D_L24_00227408.inc"
};

GcsSpawnVolume gcsmegarock_spawn_volume[1] = {
#include "data_inc/D_L24_00227418.inc"
};

GCSENEMY_EmitterSlot gcsmegarock_emitter[1] = {
#include "data_inc/D_L24_00227438.inc"
};

GcsSpawnVolume gcsletter_spawn_volume[1] = {
#include "data_inc/D_L24_00227448.inc"
};

GCSENEMY_EmitterSlot gcsletter_emitter[1] = {
#include "data_inc/D_L24_00227468.inc"
};

/* Used by the alternate wave of letters. */
GCSENEMY_Emitter gcsletter_alternate_emitter[1] = {
#include "data_inc/D_L24_00227478.inc"
};

/* Numbers that no code reads. */
s32 D_L24_00227484[3] = {
#include "data_inc/D_L24_00227484.inc"
};

s32 gcs_test_second_fan_texture[1] = {
#include "data_inc/D_L24_00227490.inc"
};

f32 D_L24_00227494[2] = {
#include "data_inc/D_L24_00227494.inc"
};

s32 gcs_test_third_fan_texture[2] = {
#include "data_inc/D_L24_0022749C.inc"
};

char gcs_class_name[8] = {
#include "data_inc/D_L24_00259320.inc"
};

/* Jump table of a switch. */
u32 switch_gcs_game_state_update[6] = {
#include "data_inc/D_L24_00259390.inc"
};

char gcs_weapons_help_name[16] = {
#include "data_inc/D_L24_002593B0.inc"
};

/* Jump table of a switch. */
u32 switch_gcs_load_rail_payload[8] = {
#include "data_inc/D_L24_002593C0.inc"
};

char gcs_update_profile_name[16] = {
#include "data_inc/D_L24_002593E0.inc"
};

char gcs_asteroid_class_name[16] = {
#include "data_inc/D_L24_00259BB0.inc"
};

char gcs_models_class_name[16] = {
#include "data_inc/D_L24_00259C28.inc"
};

char gcs_ship_class_name[16] = {
#include "data_inc/D_L24_00259CA0.inc"
};

char gcs_wave_bomber_grid_class_name[24] = {
#include "data_inc/D_L24_00259D30.inc"
};

char gcs_wave_corvette_grid_class_name[24] = {
#include "data_inc/D_L24_00259DB0.inc"
};

char gcs_wave_credits_grid_class_name[24] = {
#include "data_inc/D_L24_00259E30.inc"
};

char gcs_wave_lancer_grid_class_name[24] = {
#include "data_inc/D_L24_00259EB0.inc"
};

char gcs_wave_maxi_grid_class_name[24] = {
#include "data_inc/D_L24_00259F30.inc"
};

char gcs_wave_mega_rock_grid_class_name[24] = {
#include "data_inc/D_L24_00259FB0.inc"
};

char gcs_wave_mini_grid_class_name[24] = {
#include "data_inc/D_L24_0025A030.inc"
};

char gcs_wave_poppler_grid_class_name[24] = {
#include "data_inc/D_L24_0025A0B0.inc"
};

char gcs_wave_trawler_grid_class_name[24] = {
#include "data_inc/D_L24_0025A130.inc"
};

char gcs_pvars_name[16] = {
#include "data_inc/D_L24_0025A7E0.inc"
};

char gcs_models_pvars_name[16] = {
#include "data_inc/D_L24_0025A7F0.inc"
};

char gcs_wave_corvette_grid_pvars_name[32] = {
#include "data_inc/D_L24_0025A800.inc"
};

char gcs_wave_mini_grid_pvars_name[24] = {
#include "data_inc/D_L24_0025A820.inc"
};

char gcs_wave_maxi_grid_pvars_name[24] = {
#include "data_inc/D_L24_0025A838.inc"
};

char gcs_wave_bomber_grid_pvars_name[24] = {
#include "data_inc/D_L24_0025A850.inc"
};

char gcs_wave_lancer_grid_pvars_name[24] = {
#include "data_inc/D_L24_0025A868.inc"
};

char gcs_wave_poppler_grid_pvars_name[32] = {
#include "data_inc/D_L24_0025A880.inc"
};

char gcs_wave_trawler_grid_pvars_name[32] = {
#include "data_inc/D_L24_0025A8A0.inc"
};

char gcs_wave_mega_rock_grid_pvars_name[32] = {
#include "data_inc/D_L24_0025A8C0.inc"
};

char gcs_wave_credits_grid_pvars_name[32] = {
#include "data_inc/D_L24_0025A8E0.inc"
};

VectorSlot gcs_camera_eye[1] = {
#include "data_inc/D_L24_0025A900.inc"
};

GcsLevelConfig gcs_level_configs[2] = {
#include "data_inc/D_L24_0025A910.inc"
};

GcsReward gcs_reward_weights[12] = {
#include "data_inc/D_L24_0025A958.inc"
};

/* By the number of times that a wave was rewarded before. */
GcsReward gcs_repeated_reward_scales[3] = {
#include "data_inc/D_L24_0025AA18.inc"
};

f32 gcs_ammo_per_pickup[1] = {
#include "data_inc/D_L24_0025AA48.inc"
};

f32 D_L24_0025AA4C[1] = {
#include "data_inc/D_L24_0025AA4C.inc"
};

f32 gcs_health_per_pickup[2] = {
#include "data_inc/D_L24_0025AA50.inc"
};

VectorSlot gcs_speck_box_center[1] = {
#include "data_inc/D_L24_0025AA58.inc"
};

VectorSlot gcs_speck_box_half_size[1] = {
#include "data_inc/D_L24_0025AA68.inc"
};

GcsWaveTypes gcs_wave_types[1] = {
#include "data_inc/D_L24_0025AA78.inc"
};

/* Reward of a wave by the type of its enemies. */
s32 gcs_wave_reward_ids[10] = {
#include "data_inc/D_L24_0025AAE8.inc"
};

ACTOR_Type gcs_flying_animated_actor_type[1] = {
#include "data_inc/D_L24_0025AB10.inc"
};

GcsEntityKinds gcs_entity_kinds[1] = {
#include "data_inc/D_L24_0025AB38.inc"
};

char gcs_asteroid_pvars_name[24] = {
#include "data_inc/D_L24_0025ABF0.inc"
};

ACTOR_Type gcs_enemy_bomb_actor_type[1] = {
#include "data_inc/D_L24_0025ACA8.inc"
};

ColliderCallbacks gcs_enemy_bomb_callbacks[1] = {
#include "data_inc/D_L24_0025ACD0.inc"
};

GcsMissileGun gcs_enemy_missile_guns[2] = {
#include "data_inc/D_L24_0025ACF8.inc"
};

/* Entry of the bullet guns for each gun. */
s32 gcs_enemy_gun_bullet_indices[14] = {
#include "data_inc/D_L24_0025ADF8.inc"
};

/* Entry of the bolt guns for each gun. */
s32 gcs_enemy_gun_bolt_indices[14] = {
#include "data_inc/D_L24_0025AE30.inc"
};

/* Entry of the missile guns for each gun. */
s32 gcs_enemy_gun_missile_indices[14] = {
#include "data_inc/D_L24_0025AE68.inc"
};

char gcs_ship_pvars_name[16] = {
#include "data_inc/D_L24_0025C1E8.inc"
};

ACTOR_Type gcs_firecracker_sorted_actor_type[1] = {
#include "data_inc/D_L24_0025C660.inc"
};

ACTOR_Type gcs_firecracker_sorted_directed_actor_type[1] = {
#include "data_inc/D_L24_0025C688.inc"
};

ACTOR_Type gcs_firecracker_no_smoke_actor_type[1] = {
#include "data_inc/D_L24_0025C6B0.inc"
};

ACTOR_Type gcs_firecracker_trail_actor_type[1] = {
#include "data_inc/D_L24_0025C6D8.inc"
};

ACTOR_Type gcs_enemy_missile_actor_type[1] = {
#include "data_inc/D_L24_0025C728.inc"
};

ColliderCallbacks gcs_enemy_missile_callbacks[1] = {
#include "data_inc/D_L24_0025C750.inc"
};

ACTOR_Type gcs_player_missile_actor_type[1] = {
#include "data_inc/D_L24_0025C778.inc"
};

GCS_HitInfo gcs_player_bullet_hit[1] = {
#include "data_inc/D_L24_0025C7A0.inc"
};

GcsWaveFormation gcsletter_wave_formation[1] = {0}; /* D_L24_0025C7F0 */

GcsWaveFormation gcsmini_and_gcspoppler_wave_formation[1] = {
#include "data_inc/D_L24_0025C7F8.inc"
};

GcsWaveFormation gcsmini_launched_and_gcsmegarock_wave_formation[1] = {
#include "data_inc/D_L24_0025C800.inc"
};

GcsWaveFormation gcsmaxi_and_gcstrawler_wave_formation[1] = {
#include "data_inc/D_L24_0025C808.inc"
};

GcsWaveFormation gcscorvette_wave_formation[1] = {
#include "data_inc/D_L24_0025C810.inc"
};

GcsWaveFormation gcsbomber_wave_formation[1] = {
#include "data_inc/D_L24_0025C818.inc"
};

GcsWaveFormation gcslancer_wave_formation[1] = {
#include "data_inc/D_L24_0025C820.inc"
};

MobyTypeInfo GCS_Asteroid_typeInfo[1] = {
#include "data_inc/GCS_Asteroid_typeInfo.inc"
};

MobyTypeInfo GCS_Models_typeInfo[1] = {
#include "data_inc/GCS_Models_typeInfo.inc"
};

MobyTypeInfo GCS_Ship_typeInfo[1] = {
#include "data_inc/GCS_Ship_typeInfo.inc"
};

MobyTypeInfo GCS_WaveBomberGrid_typeInfo[1] = {
#include "data_inc/GCS_WaveBomberGrid_typeInfo.inc"
};

MobyTypeInfo GCS_WaveCorvetteGrid_typeInfo[1] = {
#include "data_inc/GCS_WaveCorvetteGrid_typeInfo.inc"
};

MobyTypeInfo GCS_WaveCreditsGrid_typeInfo[1] = {
#include "data_inc/GCS_WaveCreditsGrid_typeInfo.inc"
};

MobyTypeInfo GCS_WaveLancerGrid_typeInfo[1] = {
#include "data_inc/GCS_WaveLancerGrid_typeInfo.inc"
};

MobyTypeInfo GCS_WaveMaxiGrid_typeInfo[1] = {
#include "data_inc/GCS_WaveMaxiGrid_typeInfo.inc"
};

MobyTypeInfo GCS_WaveMegaRockGrid_typeInfo[1] = {
#include "data_inc/GCS_WaveMegaRockGrid_typeInfo.inc"
};

MobyTypeInfo GCS_WaveMiniGrid_typeInfo[1] = {
#include "data_inc/GCS_WaveMiniGrid_typeInfo.inc"
};

MobyTypeInfo GCS_WavePopplerGrid_typeInfo[1] = {
#include "data_inc/GCS_WavePopplerGrid_typeInfo.inc"
};

MobyTypeInfo GCS_WaveTrawlerGrid_typeInfo[1] = {
#include "data_inc/GCS_WaveTrawlerGrid_typeInfo.inc"
};

MobyTypeInfo GCS_typeInfo[1] = {
#include "data_inc/GCS_typeInfo.inc"
};

/* Text that the waves spell out now. */
s32 g_gcs_curtextId[2] = {
#include "data_inc/g_gcs_curtextId.inc"
};

/* Default settings of the waves, in the order of the wave types. */
GcsWaveDefaults g_gcs_waveDefaults[1] = {
#include "data_inc/g_gcs_waveDefaults.inc"
};

f32 s_gcs_testRadius[1] = {
#include "data_inc/s_gcs_testRadius.inc"
};

f32 s_gcs_testZ[2] = {
#include "data_inc/s_gcs_testZ.inc"
};
