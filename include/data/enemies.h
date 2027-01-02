/* Settings of the states of enemies and other figures. */

typedef struct {
    f32 near_cosine;
    f32 near_range;
    f32 cosine;
    f32 range;
    f32 hearing_range;
    f32 hearing_level;
    f32 search_radius;
    f32 eye_offset;
    f32 height;
    f32 touch_radius;
    void *can_see_hero;
    u8 unk_2C[4];
} Alert_Config;

typedef struct {
    u32 move_animation;
    u32 guard_animation;
    NavigateParams *navigate;
    u32 unk_0C;
} AlertDefensiveConfig;

typedef struct {
    u32 animation;
    s32 unk_04;
} AlertIdleConfig;

typedef struct {
    u32 animation;
    f32 speed_min;
    f32 speed_max;
    u8 unk_0C[4];
} AlertNoticeConfig;

typedef struct {
    u32 look_animation;
    u32 walk_animation;
    u32 run_animation;
    NavigateParams *walk;
    NavigateParams *run;
    u32 unk_14;
} AlertSuspiciousConfig;

typedef struct {
    u32 animation;
    u32 land_animation;
    f32 raise_height;
    f32 raise_speed;
    f32 drop_speed;
    u8 unk_14[4];
} AmoeboidSuspendedConfig;

typedef struct {
    u32 walk_animation;
    u32 wait_animation;
    f32 wait_time;
    NavigateParams *navigate;
} AmoeboidSuspiciousConfig;

typedef struct {
    u32 animation;
    void *move;
} AnimatedMoveConfig;

typedef struct {
    s32 color;
    s32 time;
    u8 spawns_knives;
    u8 unk_09[3];
} ArenaCartSiphonConfig;

typedef struct {
    ArenaCartSiphonConfig colors[3];
    u8 unk_24[4];
} ArenaCartSiphonConfigs;

typedef struct {
    f32 min;
    f32 max;
    f32 margin;
    u8 unk_0C[4];
} AttackRange;

typedef struct {
    u32 animation;
    s32 duration;
    NavigateParams *navigate;
    f32 distance;
} BackAwayConfig;

typedef struct {
    s32 variant_min;
    s32 variant_max;
    f32 unk_08;
    f32 unk_0C;
} BackgroundPersonConfig;

typedef struct {
    u32 form_id;
    void *sound;
    AudioEventParams *audio_event;
    Confetti_EmitterConfig *confetti;
    u32 *colors;
    u32 color_count;
    u32 confetti_system;
} BackgroundPersonDamageParam;

typedef struct {
    BackgroundPersonDamageParam forms[6];
    u8 unk_A8[4];
} BackgroundPersonDamageParams;

typedef struct {
    u32 animation;
    u8 wait_for_animation;
    u8 unk_05[3];
} BasicActivatedIdleConfig;

typedef struct {
    u32 animation;
    f32 min_distance_active;
    f32 min_distance;
    f32 max_distance;
    NavigateParams *navigate;
    s32 duration;
    s32 cooldown;
} BasicChaseConfig;

typedef struct {
    BasicChaseConfig config;
    u8 unk_1C[4];
} BasicChaseConfigSlot;

typedef struct {
    u32 animation;
    f32 speed;
    f32 min_distance_active;
    f32 min_distance;
    f32 max_distance;
    void *navigate;
} BasicChaseControlledConfig;

typedef struct {
    u32 animation;
    s32 shot_count;
    f32 *shot_times;
    f32 min_speed;
    f32 max_speed;
    u32 unk_14;
} BasicFireProjectileConfig;

typedef struct {
    f32 radius;
    void *restrict_movement;
    f32 unk_08;
    f32 unk_0C;
} KnockbackConfig;

typedef struct {
    u32 animation;
    f32 frames_between_hits;
    KnockbackConfig knockback;
} BasicGetHitConfig;

typedef struct {
    s32 idle_animation;
    s32 fidget_animation;
    f32 wait_min;
    f32 wait_max;
} BasicIdleConfig;

typedef struct {
    u8 start;
    u8 loop;
    u8 land;
    u8 blend;
} LaunchAnims;

typedef struct {
    LaunchAnims animations;
    u32 min_interval;
    u32 recover_time;
    KnockbackConfig knockback;
    f32 *speeds;
    f32 *heights;
    u32 type_mask;
    u32 strength_mask;
    f32 min_health;
    u32 unk_30[2];
} BasicKnockbackConfig;

/* A blow: the times when it hits and when it turns, and its entry in the attack table. */
typedef struct {
    u32 attack_animation;
    u32 idle_animation;
    f32 hit_start;
    f32 hit_end;
    f32 cooldown;
    f32 unk_14;
    f32 range;
    f32 unk_1C;
    SpringParams *turn;
    f32 turn_start;
    f32 turn_end;
    u32 attack_id;
    u8 finish_attack;
    u8 timed;
    u8 unk_32[2];
    f32 duration;
} BasicMeleeConfig;

typedef struct {
    u32 animation;
    NavigateParams *navigate;
    f32 clamp_distance;
    u8 unk_0C[4];
} BasicNavigateToPointConfig;

typedef struct {
    s32 walk_animation;
    s32 wait_animation;
    s32 other_wait_animation;
    void *navigate;
    u32 min_radius;
    u32 max_radius;
    f32 min_wait;
    f32 max_wait;
} BasicNavWanderConfig;

typedef struct {
    u32 animation;
    f32 duration;
    f32 speed;
    f32 start;
    u8 loop;
    u8 snap;
    u8 unk_12[6];
} BasicPlayAnimConfig;

/* A state that turns to its target; the facing is the cosine that ends it. */
typedef struct {
    u32 animation;
    f32 facing_cosine;
    SpringParams *turn;
    u8 unk_0C[4];
} BasicTurnToTargetConfig;

typedef struct {
    u32 walk_animation;
    u32 reach_animation;
    f32 range;
    NavigateParams *navigate;
} CasinoGuard_GetClankConfig;

typedef struct {
    u32 walk_animation;
    u32 stand_animation;
    NavigateParams *navigate;
    u8 unk_0C[4];
} CasinoGuard_GoToPostConfig;

typedef struct {
    u32 start_animation;
    u32 talk_animation;
    u32 unk_08;
    u8 unk_0C[4];
} CasinoGuard_TalkConfig;

typedef struct {
    u32 type_id;
    u32 animation;
} CaughtAnimation;

typedef struct {
    u32 bone;
    Vec3 offset;
    f32 height;
    f32 width;
} CensorBarConfig;

typedef struct {
    u32 animation;
    u32 idle_animation;
    u32 remove_animation;
    s32 bone;
    f32 animation_speed;
    f32 remove_speed;
} ClankDisguiseParams;

/* Until a time of the climb, the height gained in every frame. */
typedef struct {
    f32 end_time;
    f32 rise;
} ClimbStep;

typedef struct {
    u32 animation;
    f32 hit_start;
    f32 hit_end;
    f32 delay;
    f32 hit_forward;
    f32 hit_up;
    f32 hit_radius;
    f32 range;
    f32 min_cosine;
    u32 attack;
} ConditionalMeleeConfig;

typedef struct {
    u32 bone;
    Vec3 normal;
    Vec3 offset;
    f32 scale;
} CuffLinkBombConfig;

typedef struct {
    u32 walk_animation;
    u32 wait_animation;
    f32 wait_time;
    NavigateParams *navigate;
} DroneSuspiciousConfig;

typedef struct {
    u32 walk_animation;
    u32 wait_animation;
    f32 slow_range;
    f32 speed;
    f32 wait_min;
    f32 wait_max;
    s32 unk_18;
    u8 unk_1C[4];
} EnemyPatrolConfig;

/* One attack of an enemy. Each damage has a value for the first game and one for the replay. */
typedef struct {
    f32 damage[2];
    u32 id;
    s32 strength;
    s32 type;
    u32 unk_14[3];
} EnemyStats_AttackData;

typedef struct {
    u32 id;
    f32 health[2];
    EnemyStats_AttackData attacks[6];
} EnemyStats_EnemyData;

/* A table of enemies and the word that aligns the object after it. */
typedef struct {
    EnemyStats_EnemyData enemies[1];
    u32 unk_CC;
} EnemyStatsTable1;

typedef struct {
    EnemyStats_EnemyData enemies[11];
    u32 unk_8C4;
} EnemyStatsTable11;

typedef struct {
    EnemyStats_EnemyData enemies[15];
    u32 unk_BF4;
} EnemyStatsTable15;

typedef struct {
    EnemyStats_EnemyData enemies[17];
    u32 unk_D8C;
} EnemyStatsTable17;

typedef struct {
    EnemyStats_EnemyData enemies[3];
    u32 unk_264;
} EnemyStatsTable3;

typedef struct {
    EnemyStats_EnemyData enemies[5];
    u32 unk_3FC;
} EnemyStatsTable5;

typedef struct {
    u32 animation;
    u32 end_animation;
    f32 distance;
    u8 restart;
    u8 unk_0D[3];
} EnemyTakeDownConfig;

typedef struct {
    u32 animation;
    s32 shot_count;
    f32 *shot_times;
    f32 min_speed;
    f32 max_speed;
    Vec3 local_fire_position;
    s32 cooldown;
    Vec3 bone_fire_position;
    u32 bone;
    f32 min_distance;
    SpringParams turn;
    u8 unk_44[4];
} FireProjectileLOSConfig;

typedef struct {
    s32 aim_animation;
    s32 charge_animation;
    u8 charge_timed;
    u8 unk_09[3];
    s32 fire_animation;
    s32 recover_animation;
    u8 shot_count;
    u8 unk_15[3];
    f32 *shot_times;
    s32 turn_animation;
    NavigateParams *turn;
    Vec3 fire_position;
    s32 bone;
    f32 aim_speed;
    f32 charge_speed;
    f32 fire_speed;
    f32 recover_speed;
    f32 projectile_speed;
    f32 lead_min;
    f32 lead_max;
} FireProjectileWithTurnConfig;

typedef struct {
    f32 charge_time;
    f32 delay;
    f32 distance_max;
    f32 distance_min;
    u8 repeat_count;
    u8 turn_first;
    u8 turn_while_aiming;
    u8 turn_while_firing;
    f32 facing_cos;
    u8 predict;
    u8 unk_19[3];
    u32 unk_1C;
} FireProjectileWithTurnParams;

typedef struct {
    Matrix matrix;
    f32 unk_40[3];
    f32 strength;
    f32 damping;
    f32 spread;
} FireShoulderInfo;

typedef struct {
    s32 gondola_count;
    s32 streck_system;
    s32 stage;
    u32 unk_0C;
} GondolaChaseState;

/* The damage of each hazard in a level, in the first game and in the replay. */
typedef struct {
    f32 damage[3][2];
} HazardDamage;

typedef struct {
    BasicNavigateToPointConfig *unk_00;
    BasicNavigateToPointConfig *navigation;
    u32 flags;
    f32 unk_0C;
} HenchbotGoToTargetConfig;

/* How a henchbot turns to its target. */
typedef struct {
    s32 unk_00;
    f32 facing;
    SpringParams *spring;
    u32 unk_0C;
} HenchbotTurnConfig;

typedef struct {
    u32 star_bone;
    u32 star_spread;
    u32 animation;
    f32 animation_speed;
    s32 end_animation;
    s32 unk_14;
} HypnotizedConfig;

typedef struct {
    u32 turn_animation;
    u32 wait_animation;
    f32 turn_step;
    s32 wait_frames;
    s32 unk_10;
    u8 unk_14[4];
} IdleSearchConfig;

typedef struct {
    s32 delay;
    s32 cooldown;
} JackAttackPause;

typedef struct {
    JackAttackPause cards;
    JackAttackPause bombs;
    JackAttackPause hats;
    JackAttackPause missiles;
    JackAttackPause henchbots;
} JackAttackPauses;

typedef struct {
    f32 gravity;
    SpringParams turn;
    s32 air_frames;
    u8 unk_14[4];
} JumpDownConfig;

typedef struct {
    LaunchAnims hit;
    LaunchAnims deadly_hit;
    KnockbackConfig knockback;
    f32 *speeds;
    f32 *heights;
    u8 slide_when_killed;
    u8 unk_21[7];
} KnucklesKnockbackConfig;

/* The animations of a body that is thrown; the blend is in hundredths of a second. */
typedef struct {
    LaunchAnims animations;
    u8 unk_04[4];
} LaunchAnimsSlot;

typedef struct {
    f32 start_range;
    f32 keep_range;
    f32 min_dot;
    u32 animation;
    NavigateParams *navigate;
    f32 near_range;
} MoveToValidFirePosConfig;

typedef struct {
    f32 start_range;
    f32 keep_range;
    f32 min_dot;
    u32 animation;
    Vec3 offset;
    NavigateParams *navigate;
    u8 needs_screen;
    u8 check_flag;
    u8 unk_22[6];
} MoveToValidFirePosLOSConfig;

typedef struct {
    SpringParams move;
    SpringParams turn;
    f32 speed;
    f32 unk_1C;
    f32 unk_20;
    f32 fall_height;
    f32 land_time;
    f32 unk_2C;
} NavigateParams;

typedef struct {
    u32 animation;
    GooSplashConfig splash;
    void *unk_1C;
} OperaAlienDeathConfig;

typedef struct {
    LaunchAnims launch;
    s32 death_animation;
    f32 knockback_radius;
    void *restrict_movement;
    u32 unk_10;
    f32 *speeds;
    f32 *heights;
    DeathSparklesParams *sparkles;
    DeathSparklesGhostParams *ghosts;
    u32 unk_24;
} OperaDeathConfig;

typedef struct {
    NavigateParams navigate;
    s32 animation;
    u32 unk_34;
} OperaEnterConfig;

typedef struct {
    f32 distance_squared_min;
    f32 distance_squared_max;
    u32 try_count;
    f32 distance;
    f32 arc;
    Vec3 muzzle;
} OperaRepositionConfig;

typedef struct {
    u32 fire_animation;
    s32 shot_count;
    f32 *shot_times;
    f32 speed_min;
    f32 speed_max;
    f32 period;
    u32 idle_animation;
    SpringParams *turn;
    Vec3 muzzle;
    u32 unk_2C;
} OperaSpewConfig;

typedef struct {
    f32 acceleration;
    f32 deceleration;
    f32 max_speed;
    f32 speed;
} PathFollowParams;

typedef struct {
    u32 move_animation;
    u32 pause_animation;
    void *move;
    u8 awake;
    u8 unk_0D[3];
} PatrolConfig;

/* How a piggy moves, and the animation for it. */
typedef struct {
    NavigateParams navigate;
    u32 unk_30[2];
    f32 unk_38;
    AnimData *animation;
} PiggyGait;

typedef struct {
    void *spawn;
    u32 enemy_id;
} PirateTypeEntry;

typedef struct {
    NavigateParams *navigate;
    s32 animation;
    s32 turn_animation;
    f32 duration;
    f32 facing_cosine;
    u8 random_start;
    u8 timed;
    u8 turn_first;
    u8 unk_17;
} PlayAnimTurnConfig;

/* Animation of a state in which an enemy dies. */
typedef struct {
    u32 animation;
    u8 unk_04[4];
} ReallyBasicDeathConfig;

typedef struct {
    u32 anim;
    u32 min_frames;
    u32 type_mask;
    u32 strength_mask;
} ReallyBasicGetHitConfig;

typedef struct {
    u32 animation;
    u8 unk_04[4];
} ReallyBasicPlayAnimConfig;

typedef struct {
    u32 move_animation;
    void *move;
    u8 mesh_group;
    u8 unk_09[7];
} RespawnConfig;

typedef struct {
    u32 move_animation;
    u32 unk_04;
    void *move;
    u8 mesh_group;
    u8 unk_0D[3];
} ReturnHomeConfig;

typedef struct {
    u32 animation;
    u8 unk_04[4];
} StateAnimation;

typedef struct {
    s32 charge_animation;
    s32 shock_animation;
    s32 end_animation;
    f32 unk_0C;
} StaticMidge_StaticConfig;

typedef struct {
    f32 distance_min;
    f32 distance_max;
    f32 screen_distance_min;
    f32 screen_distance_max;
    f32 fire_cosine;
    f32 fire_distance;
    Vec3 muzzle;
    NavigateParams navigate;
    f32 arrive_distance_squared;
    s32 arrive_time;
    s32 unk_5C;
    s32 fire_delay_min;
    s32 fire_delay_max;
    f32 swap_chance;
    s32 off_screen_time;
} StrafeConfig;

typedef struct {
    u32 animation;
    u32 unk_04;
} TangleVineTrapConfig;

typedef struct {
    u32 enemy_type;
    CensorBarConfig censor_bar;
    f32 towel_scale;
} TowelConfig;

typedef struct {
    u32 attack_animation;
    u32 idle_animation;
    u32 turn_animation;
    f32 hit_start;
    f32 hit_end;
    f32 delay;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 facing_limit;
    SpringParams *turn;
    f32 turn_start;
    f32 turn_end;
    u32 damage_type;
    f32 unk_38;
    u32 unk_3C;
} TurnAndMeleeConfig;
