/* Space combat of the giant Clank. An enemy, a bullet or a fragment is an actor of a troupe; callbacks that are not used are null. */

typedef struct {
    void *create;
    void *destroy;
    void *enter;
    void *leave;
    void *update;
    void *post_animate;
    void *post_collide;
} ActorState;

typedef struct {
    ActorState *states;
    s32 count;
} ActorStateSet;

typedef struct {
    void *damage;
    void *get_velocity;
    void *test_sphere;
    void *test_ray;
    void *test_capsule;
    void *intersect_sphere;
    void *intersect_ray;
    void *intersect_capsule;
    void *intersect_swept_sphere;
    u32 unk_24;
} ColliderCallbacks;

typedef struct {
    ActorState states[5];
    u32 unk_8C;
} FiveActorStates;

typedef struct {
    ActorState states[4];
    u32 unk_70[2];
} FourActorStates;

typedef struct {
    s32 kind;
    f32 damage;
} GCS_HitInfo;

typedef struct {
    f32 unk_00;
    f32 speed;
    f32 homing;
    f32 scale;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18[3];
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 radius_min;
    f32 radius_max;
    f32 spin_min;
    f32 spin_max;
    f32 wobble_radius_min;
    f32 wobble_radius_max;
    f32 wobble_spin_min;
    f32 wobble_spin_max;
    f32 homing_height;
    f32 unk_58;
    f32 life;
    s32 trail;
    s32 explosion;
    s32 sound;
    s32 explosion_sound;
    GCS_HitInfo hit;
} GCS_EnemyMissileConfig;

typedef struct {
    f32 width_min;
    f32 width_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 bright_min;
    f32 bright_max;
    f32 gravity;
    f32 length;
    u32 color;
    f32 drift_gain;
    f32 drift;
} GcsStreakConfig;

typedef struct {
    f32 rate;
    f32 radius_min;
    f32 radius_max;
    GcsStreakConfig particle;
    f32 time_step;
} GCS_FIRECRACKER_GlintConfig;

typedef struct {
    f32 width_min;
    f32 width_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 bright_min;
    f32 bright_max;
    f32 gravity;
    u32 color;
    f32 drift_gain;
    f32 drift;
} GcsSparkConfig;

typedef struct {
    f32 rate;
    f32 radius_min;
    f32 radius_max;
    GcsSparkConfig particle;
    f32 time_step;
} GCS_FIRECRACKER_SparkConfig;

typedef struct {
    f32 rate;
    f32 radius_min;
    f32 radius_max;
    f32 size_min;
    f32 size_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    u32 color;
    f32 unk_28[7];
    f32 time_step;
} GCS_FIRECRACKER_NoSmokePuffConfig;

typedef struct {
    f32 life;
    GCS_FIRECRACKER_SparkConfig sparks;
    GCS_FIRECRACKER_GlintConfig glints;
    GCS_FIRECRACKER_NoSmokePuffConfig puffs;
    FLASH_EmitterConfig flare;
} GCS_FIRECRACKER_NoSmokeConfig;

typedef struct {
    f32 lift;
    f32 drag;
    f32 fire_start;
    f32 fire_end;
    f32 smoke_start;
    f32 smoke_end;
    f32 fade_rate;
    f32 drift_gain;
    f32 drift;
} GcsFireSmokeMotion;

typedef struct {
    f32 rate;
    f32 radius_min;
    f32 radius_max;
    f32 unk_0C;
    FireSmokeConfig particle;
    GcsFireSmokeMotion motion;
    f32 time_step;
} GCS_FIRECRACKER_SortedPuffConfig;

typedef struct {
    f32 life;
    GCS_FIRECRACKER_SparkConfig sparks;
    GCS_FIRECRACKER_GlintConfig glints;
    GCS_FIRECRACKER_SortedPuffConfig puffs;
    FLASH_EmitterConfig flare;
} GCS_FIRECRACKER_SortedConfig;

typedef struct {
    f32 rate;
    f32 radius_min;
    f32 radius_max;
    f32 height_min;
    f32 height_max;
    GcsSparkConfig particle;
    f32 time_step;
} GCS_FIRECRACKER_SortedTrailSparkConfig;

typedef struct {
    f32 rate;
    f32 radius_min;
    f32 radius_max;
    f32 height_min;
    f32 height_max;
    GcsStreakConfig particle;
    f32 time_step;
} GCS_FIRECRACKER_SortedTrailGlintConfig;

typedef struct {
    f32 min_length;
    GCS_FIRECRACKER_SortedTrailSparkConfig sparks;
    GCS_FIRECRACKER_SortedTrailGlintConfig glints;
    GCS_FIRECRACKER_SortedPuffConfig puffs;
    FLASH_EmitterConfig flare;
} GCS_FIRECRACKER_SortedTrailConfig;

typedef struct {
    f32 density;
    f32 angle;
    f32 offset;
    GCS_FIRECRACKER_SparkConfig sparks;
    GCS_FIRECRACKER_GlintConfig glints;
    FLASH_EmitterConfig flare;
} GCS_FIRECRACKER_SplashConfig;

typedef struct {
    Vec3 center;
    f32 radius_min;
    f32 radius_max;
    FireSmokeConfig *config;
    GcsFireSmokeMotion *motion;
} GCS_FIRESMOKE_SphereEmitter;

typedef struct {
    f32 lifetime;
    f32 unk_04;
    f32 unk_08;
    f32 scale;
    f32 unk_10;
    f32 radius;
    f32 search_radius;
    f32 unk_1C[3];
    f32 offset;
    f32 unk_2C[8];
    s32 unk_4C[2];
    GCS_HitInfo hit;
} GCS_PlayerMissileConfig;

typedef struct {
    Vec3 position;
    f32 delay;
    f32 lifetime;
} GcsWaveJitter;

typedef struct {
    s32 mode;
    GcsWaveFormation *formation;
    void *start;
    void *get_reward;
    s32 type;
    Vec3 position;
    f32 delay;
    f32 lifetime;
    GCSENEMY_EmitterSlot *emitter;
    void *behaviour;
    s32 unk_30;
    GcsWaveJitter jitter_min;
    u32 unk_48[2];
    s32 unk_50;
    GcsWaveJitter jitter_max;
    u32 unk_68[2];
    f32 yaw;
    f32 pitch;
    f32 roll;
    Vec3 scale;
    f32 delay_scale;
    f32 lifetime_scale;
    f32 delay_step;
    u32 flags;
    u32 seed;
} GCS_WaveConfig;

typedef struct {
    f32 yaw;
    f32 pitch;
    f32 roll;
    s32 mirrored_axis;
} GcsAimFrame;

typedef struct {
    f32 distance;
    f32 unk_04;
    f32 end_speed;
    f32 speed;
    f32 unk_10;
    f32 unk_14;
    s32 step_count;
    f32 length;
    u32 start_color;
    u32 end_color;
    f32 unk_28;
    f32 unk_2C;
    f32 time;
    f32 speed_ratio;
    f32 span;
    f32 inverse_span;
    f32 step;
    f32 red;
    f32 red_range;
    f32 green;
    f32 green_range;
    f32 blue;
    f32 blue_range;
    f32 inverse_speed;
} GCSPAR_EnemyBoltConfig;

typedef struct {
    s32 system;
    FLASH_EmitterConfig config;
} GcsGunFlash;

typedef struct {
    s32 system;
    GCSPAR_EnemyBoltConfig config;
    GcsGunFlash flash;
} GcsBoltGun;

typedef struct {
    f32 max_speed;
    f32 acceleration;
    f32 unk_08[5];
    f32 inverse_speed;
} GcsFleeConfig;

typedef struct {
    f32 wait_min;
    f32 wait_max;
    Vec3 half_range;
    f32 max_speed;
    f32 max_acceleration;
    f32 wait_scale;
    f32 distance;
    Vec3 range;
    f32 inverse_duration;
    f32 ease_time;
} GCSBOMBER_EvadeStateConfig;

typedef struct {
    OscillatorRange ranges[4];
    f32 unk_40[4];
} GCSENEMY_HoverMotorConfig;

typedef struct {
    OscillatorRange ranges[2];
    u32 starts_spinning;
    f32 first_wait_min;
    f32 first_wait_max;
    f32 wait_min;
    f32 wait_max;
    u32 unk_34[4];
} GCSENEMY_WiggleMotorConfig;

typedef struct {
    f32 gain;
    f32 roll_scale;
    f32 stiffness;
    f32 damping;
} GCSENEMY_BankMotorConfig;

typedef struct {
    f32 from_position;
    f32 from_velocity;
    f32 velocity_from_position;
    f32 velocity_from_velocity;
} SpringStepFactors;

typedef struct {
    f32 push;
    f32 angle;
    f32 unk_08;
    f32 unk_0C;
    SpringStepFactors spring;
    u32 unk_20;
} GCSENEMY_RecoilMotorConfig;

typedef struct {
    s32 start_state;
    f32 health;
    s32 gun;
    f32 unk_0C;
    f32 speed;
    GcsFleeConfig flee;
    f32 unk_34[2];
    GCSBOMBER_EvadeStateConfig evade;
    GCSENEMY_HoverMotorConfig hover;
    GCSENEMY_WiggleMotorConfig wiggle;
    GCSENEMY_BankMotorConfig bank;
    f32 recoil_scale;
    GCSENEMY_RecoilMotorConfig recoil;
} GCSBOMBER_Config;

typedef struct {
    f32 speed;
    f32 unk_04;
    f32 fade_start;
    f32 range;
    f32 unk_10;
    f32 unk_14;
} GCSPAR_EnemyBulletConfig;

typedef struct {
    s32 system;
    GCSPAR_EnemyBulletConfig config;
    GcsGunFlash flash;
} GcsBulletGun;

typedef struct {
    f32 max_speed;
    f32 acceleration;
    f32 unk_08[6];
    f32 inverse_speed;
} GcsFleeConfigLong;

typedef struct {
    s32 gun;
    f32 delay;
    f32 period;
} GCSENEMY_TurretConfig;

typedef struct {
    s32 state_set;
    f32 health;
    f32 flee_limit;
    f32 speed;
    f32 acceleration;
    f32 pitch;
    GcsFleeConfigLong flee;
    f32 inactive_start;
    f32 inactive_end;
    s32 wave;
    s32 launch_count;
    f32 first_delay;
    f32 delay;
    u32 wrap;
    f32 active_start;
    f32 active_end;
    GCSENEMY_TurretConfig turrets[8];
    GCSENEMY_HoverMotorConfig hover;
    GCSENEMY_WiggleMotorConfig wiggle;
    f32 flee_distance;
} GCSCORVETTE_Config;

/* Where enemies appear and how large they are. */
typedef struct {
    GcsSpawnVolume *volume;
    f32 min_scale;
    f32 max_scale;
} GCSENEMY_Emitter;

typedef struct {
    GCSENEMY_Emitter emitter;
    u8 unk_0C[4];
} GCSENEMY_EmitterSlot;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    SpringStepFactors spring;
} GCSENEMY_KnockMotorConfig;

typedef struct {
    s32 aim_mode;
    s32 yaw_bone;
    s32 barrel_bone;
    s32 unk_0C;
    GcsAimFrame yaw_frame;
    GcsAimFrame pitch_frame;
    Vec3 muzzles[6];
    s32 burst_count;
    f32 burst_interval;
    f32 min_cosine;
    f32 yaw_offset;
    f32 yaw_rate;
    f32 yaw_decay;
    f32 min_angle;
    f32 max_angle;
    f32 pitch_offset;
    f32 pitch_rate;
    f32 pitch_decay;
    f32 wander_time_min;
    f32 wander_time_max;
    f32 wander_yaw_min;
    f32 wander_yaw_max;
    f32 wander_yaw_rate;
    f32 wander_yaw_decay;
    f32 wander_pitch_min;
    f32 wander_pitch_max;
    f32 wander_pitch_rate;
    f32 wander_pitch_decay;
} GCSENEMY_TurretForm;

typedef struct {
    void *init;
    void *reset;
    void *first_update;
    void *emit;
    void *get_active_count;
} GcsEntityKind;

typedef struct {
    GcsEntityKind kinds[9];
    u32 unk_B4;
} GcsEntityKinds;

typedef struct {
    f32 steer_speed;
    f32 max_speed;
    f32 min_cosine;
    f32 speed_min;
    f32 speed_max;
    f32 spin_min_cosine;
    f32 spin_speed;
    f32 unk_1C;
    f32 blend_distance;
    f32 blend_time_min;
    f32 blend_time_max;
    f32 drag;
    f32 decay;
    f32 inverse_speed;
} GcsFighterLaunchConfig;

typedef struct {
    f32 wait_min;
    f32 wait_max;
    Vec3 extent;
    f32 speed;
    f32 acceleration;
    f32 turns;
    f32 unk_20[2];
    f32 wait_scale;
    f32 distance;
    Vec3 move;
    f32 rate;
    f32 blend;
    f32 roll_angle;
} GcsFighterEvadeConfig;

typedef struct {
    s32 start_state;
    f32 health;
    s32 gun;
    f32 appear_speed;
    f32 appear_acceleration;
    f32 appear_roll;
    GcsFighterLaunchConfig launch;
    GcsFleeConfigLong flee;
    f32 unk_74[2];
    GcsFighterEvadeConfig evade;
    GCSENEMY_HoverMotorConfig hover;
    GCSENEMY_WiggleMotorConfig wiggle;
    u32 unk_158[2];
} GcsFighterConfig;

typedef struct {
    GcsFireSmokeMotion motion;
    u32 unk_24;
} GcsFireSmokeMotionSlot;

typedef struct {
    f32 max_speed;
    f32 acceleration;
    f32 unk_08;
    Vec3 point;
    f32 inverse_speed;
} GcsFleeToPointConfig;

typedef struct {
    f32 life;
    f32 unk_04;
    f32 speed_min;
    f32 speed_max;
    f32 cone;
    f32 spin_min;
    f32 spin_max;
    f32 acceleration;
    f32 drift;
    u32 unk_24;
} GCSFRAG_Config;

typedef struct {
    f32 yaw;
    f32 pitch;
} GcsGunAngles;

typedef struct {
    s32 bone;
    f32 yaw;
    f32 pitch;
    Vec3 offset;
} GcsJetMount;

typedef struct {
    f32 wait_min;
    f32 wait_max;
    Vec3 half_range;
    f32 max_speed;
    f32 max_acceleration;
    f32 unk_1C[3];
    f32 wait_scale;
    f32 distance;
    Vec3 range;
    f32 inverse_duration;
    f32 ease_time;
} GCSLANCER_StrafeStateConfig;

typedef struct {
    s32 start_state;
    f32 health;
    f32 shield;
    f32 speed;
    f32 acceleration;
    GcsFleeConfig flee;
    GCSLANCER_StrafeStateConfig strafe;
    GCSENEMY_HoverMotorConfig hover;
    GCSENEMY_WiggleMotorConfig wiggle;
    f32 inverse_shield;
} GCSLANCER_Config;

typedef struct {
    s32 bone;
    Vec3 center;
    Vec3 extent;
} GcsLauncherDoor;

typedef struct {
    GcsLauncherDoor door;
    u32 unk_1C;
} GcsLauncherDoorSlot;

typedef struct {
    s32 start_state;
    f32 health;
    s32 unk_08;
    f32 speed;
    f32 acceleration;
    f32 turn;
    GcsFleeConfigLong flee;
    f32 idle_time;
    f32 unk_40;
    GCSENEMY_HoverMotorConfig hover;
    GCSENEMY_WiggleMotorConfig wiggle;
    u32 unk_D8[2];
} GCSLETTER_Config;

typedef struct {
    f32 bolts;
    f32 health;
    f32 score;
    f32 ammo;
} GcsReward;

typedef struct {
    u32 sky_before;
    u32 sky_after;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    GcsReward target;
} GcsLevelConfig;

typedef struct {
    s32 state_set;
    f32 health;
    s32 flee_mode;
    f32 speed;
    f32 acceleration;
    GcsFleeConfig flee;
    GcsFleeToPointConfig flee_to_point;
    f32 turret_delay;
    f32 turret_period;
    GCSENEMY_TurretConfig turrets[3];
    GCSENEMY_HoverMotorConfig hover;
    GCSENEMY_WiggleMotorConfig wiggle;
    f32 recoil_scale;
    GCSENEMY_RecoilMotorConfig recoil;
} GCSMAXI_Config;

typedef struct {
    Vec3 position;
    f32 unk_0C;
    Vec3 unk_10;
} GcsPatrolPoint;

typedef struct {
    s32 state_set;
    f32 health;
    f32 unk_08;
    f32 spin_speed;
    s32 flee_mode;
    f32 speed;
    f32 acceleration;
    GcsFleeConfig flee;
    GcsFleeToPointConfig flee_to_point;
    GcsPatrolPoint patrol[4];
    u32 patrol_closed;
    f32 turret_delay;
    f32 turret_period;
    s32 wave;
    s32 launch_count;
    f32 first_delay;
    f32 delay;
    u32 wrap;
    GCSENEMY_TurretConfig turrets[4];
    GCSENEMY_HoverMotorConfig hover;
    GCSENEMY_WiggleMotorConfig wiggle;
    f32 recoil_scale;
    GCSENEMY_RecoilMotorConfig recoil;
} GCSMEGAROCK_Config;

typedef struct {
    s32 model;
    s32 firecracker;
    GCS_EnemyMissileConfig config;
} GcsMissileGun;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 hit_radius;
    f32 fade_start;
    f32 range;
    s32 count;
    f32 unk_18;
    f32 unk_1C;
    f32 derived[6];
} GCSPAR_PlayerBulletTrailConfig;

typedef struct {
    s32 form;
    f32 unk_04;
    f32 spin_step;
    f32 scale;
    s32 flare;
    f32 flare_scale;
    f32 cosine;
    f32 sine;
} GCSPICKUPMODEL_Config;

typedef struct {
    f32 time;
    s32 bone;
    Vec3 offset;
} GcsRocketMount;

typedef struct {
    f32 speed;
    s32 next_animation;
    f32 blend_time;
} GcsShipAnimation;

typedef struct {
    s32 model;
    s32 firecracker;
    GCS_PlayerMissileConfig config;
    u32 unk_64;
} GcsShipRocket;

typedef struct {
    void *callbacks[16];
    u32 unk_40;
    s32 unk_44;
} GcsShipState;

typedef struct {
    f32 delay;
    f32 duration;
    f32 interval_min;
    f32 interval_max;
    f32 scale_min;
    f32 scale_max;
    f32 start_value;
    f32 end_value;
    f32 unk_20;
    f32 unk_24;
    s32 source;
    u32 unk_2C;
} GCSSOUND_EmitterConfig;

typedef struct {
    u32 sound;
    f32 volume;
    f32 unk_08;
    f32 unk_0C;
    f32 range;
    u32 unk_14;
    f32 unk_18;
    f32 fade_in_step;
    f32 fade_out_step;
    s32 max_count;
    f32 loop_volume;
} GcsSoundSource;

typedef struct {
    s32 type;
    f32 angle_start;
    f32 angle_end;
    f32 angle_spread;
    Vec3 offset;
    u32 unk_1C;
} GcsSpawnVolume;

typedef struct {
    char text[64];
} GcsTextLine;

typedef struct {
    s32 state_set;
    f32 health;
    f32 critical_health;
    s32 flee_mode;
    f32 speed;
    f32 acceleration;
    GcsFleeConfig flee;
    GcsFleeToPointConfig flee_to_point;
    f32 turret_delay;
    f32 turret_period;
    GCSENEMY_TurretConfig turrets[3];
    GCSENEMY_HoverMotorConfig hover;
    GCSENEMY_WiggleMotorConfig wiggle;
    f32 recoil_scale;
    GCSENEMY_RecoilMotorConfig recoil;
} GCSTRAWLER_Config;

typedef struct {
    GCS_WaveConfig configs[11];
    u32 unk_6B4;
} GcsWaveDefaults;

typedef struct {
    s32 columns;
    s32 rows;
} GcsWaveFormation;

typedef struct {
    u32 type;
    void *load;
    void *get_index;
} GcsWaveType;

typedef struct {
    GcsWaveType types[9];
    u32 unk_6C;
} GcsWaveTypes;

typedef struct {
    ActorState states[3];
    u32 unk_54;
} ThreeActorStates;

typedef struct {
    GCSENEMY_TurretForm forms[3];
    u32 unk_264;
} ThreeTurretForms;
