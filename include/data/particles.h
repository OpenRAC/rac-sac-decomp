/* Settings and emitters of the particle systems. The names with capitals are those of the game. */

typedef struct {
    f32 gravity;
    f32 spin_kept;
    f32 unk_08;
    f32 bounce;
    f32 unk_10;
    f32 upright_damping;
    f32 rest_speed;
    f32 unk_1C;
    f32 ground_normal;
    f32 unk_24;
    s32 max_contacts;
    f32 min_time;
    f32 min_bounce_time;
    f32 skin_time;
    f32 look_ahead;
    f32 look_height;
    u32 include_mask;
    u32 exclude_mask;
    f32 look_ahead_squared;
    f32 look_height_twice;
    f32 inverse_gravity;
} BALLPHYSICS_Config;

typedef struct {
    BALLPHYSICS_Config config;
    u8 unk_54[4];
} BALLPHYSICS_ConfigSlot;

typedef struct {
    f32 size_min;
    f32 size_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    u32 color;
    f32 shade_min;
    f32 shade_max;
    f32 size_step;
    f32 life_step;
    f32 speed_step;
    f32 shade_step;
} BLAST_EmitterConfig;

typedef struct {
    BLAST_EmitterConfig config;
    u8 unk_34[4];
} BLAST_EmitterConfigSlot;

typedef struct {
    f32 lift;
    f32 drag;
    f32 size_end;
    f32 size_gain;
    f32 unk_10;
    s32 row;
    s32 row_shift;
} BLAST_GroupConfig;

typedef struct {
    f32 speed_max;
    f32 speed_min;
    f32 rate;
    f32 angle_min;
    f32 angle_max;
    f32 distance_min;
    f32 distance_max;
    f32 velocity_scale;
    GENPAR_BoatSprayConfig *particles;
} BoatSprayConfig;

typedef struct {
    BoatSprayConfig spray;
    u32 unk_24;
} BoatSprayConfigSlot;

typedef struct {
    f32 speed;
    f32 first_size;
    f32 unk_08;
    f32 fade_start;
    f32 range;
    s32 card_count;
    f32 last_size;
    f32 length;
    f32 decay;
    f32 fade_rate;
    f32 size_step;
    f32 spacing;
    f32 unk_30;
    f32 motion_scale;
} BulletTrailConfig;

/* Particles on turning arcs. */
typedef struct {
    f32 speed;
    f32 arc_min;
    f32 arc_max;
    f32 step;
    f32 size_min;
    f32 size_max;
    f32 size_ratio;
    f32 life_min;
    f32 life_max;
    f32 spin_max;
    u32 color_from;
    u32 color_to;
    u32 glow_from;
    u32 glow_to;
} ChuuninFireball_EmitterConfig;

/* A ring that grows on the ground. */
typedef struct {
    f32 radius_min;
    f32 radius_max;
    f32 speed_min;
    f32 speed_max;
    f32 life_min;
    f32 life_max;
    u32 segments;
    u32 start_color;
    f32 start_scale;
    u32 color;
    f32 width;
    u32 end_color;
    f32 lift;
    u32 unk_34;
} CircleConfig;

typedef struct {
    Vec3 center;
    f32 radius_min;
    f32 radius_max;
    Vec3 axis;
    f32 min_cosine;
    Confetti_EmitterConfig *config;
    u32 *colors;
    s32 color_count;
} Confetti_ConeEmitter;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 fade_time;
    f32 width_min;
    f32 width_max;
    f32 height_min;
    f32 height_max;
    s32 columns;
    s32 rows;
    s32 unk_24;
    f32 spin_min;
    f32 spin_max;
    f32 speed_min;
    f32 speed_max;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 speed_scale;
    f32 spin_scale;
    f32 life_scale;
    f32 width_scale;
    f32 height_scale;
    f32 cell_width;
    f32 cell_height;
} Confetti_EmitterConfig;

typedef struct {
    u32 colors[3];
} ConfettiColors;

typedef struct {
    Vec3 position;
    Vec3 direction;
} ConfettiSource;

typedef struct {
    u32 first_color;
    u32 second_color;
    f32 chance;
    f32 speed;
    s32 life_min;
    s32 life_max;
    s32 spin_min;
    s32 spin_max;
    f32 size_min;
    f32 size_max;
    f32 end_size_min;
    f32 end_size_max;
    f32 angle;
} DeathSparklesGhostParams;

typedef struct {
    DeathSparklesGhostParams ghosts;
    u32 unk_34;
} DeathSparklesGhostParamsSlot;

typedef struct {
    f32 size_min;
    f32 size_max;
    f32 angle;
    s32 spin_min;
    s32 spin_max;
    s32 life_min;
    s32 life_max;
    f32 fade;
    u32 first_color;
    u32 second_color;
    f32 density;
    f32 drag;
} DeathSparklesParams;

typedef struct {
    f32 radius;
    f32 size_min;
    f32 size_max;
    f32 speed_min;
    f32 speed_max;
    f32 gravity;
    u32 bounces_min;
    u32 bounces_max;
    f32 bounce;
    f32 friction;
    u32 color_min;
    u32 color_max;
    u16 rows;
    u16 columns;
} DEBRIS_Config;

/* A debris setting and the zeros that align the object after it. */
typedef struct {
    DEBRIS_Config config;
    u8 unk_34[4];
} DEBRIS_ConfigSlot;

typedef struct {
    f32 inner_radius;
    f32 outer_radius;
    f32 area_min;
    f32 area_range;
} DECAL_CircleVolume;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    DECAL_RampKey *keys;
    s32 key_count;
    f32 life_step;
    f32 size_step;
} DECAL_CSRampConfig;

typedef struct {
    DECAL_CSRampConfig *config;
    DECAL_CircleVolume *volume;
    Vec3 *center;
    Vec3 *axis_x;
    Vec3 *axis_y;
    void *parent;
} DECAL_CSRampEmitter;

typedef struct {
    f32 time;
    u32 color;
    f32 value;
    f32 next_time;
    f32 value_slope;
    f32 color_slope[4];
} DECAL_RampKey;

typedef struct {
    DECAL_RampKey keys[5];
    u32 unk_B4;
} DECAL_FiveKeyRamp;

typedef struct {
    DECAL_RampKey keys[7];
    u32 unk_FC;
} DECAL_SevenKeyRamp;

typedef struct {
    DECAL_RampKey keys[3];
    u8 unk_6C[4];
} DECAL_ThreeKeyRamp;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 scale_min;
    f32 scale_max;
    f32 unk_10[4];
    f32 delay_min;
    f32 delay_max;
} DirtTrailConfig;

/* A distortion that runs along a line; the steps of sine and cosine are made at run time. */
typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 strength_min;
    f32 strength_max;
    u32 segments;
    u32 color_first;
    u32 color_second;
    u32 rim_alpha;
    f32 spin;
    f32 pulse;
    f32 turn;
    f32 tip_radius;
    f32 towards_eye;
    f32 sin_step;
    f32 cos_step;
    u32 unk_44;
} DistortPulseConfig;

/* A ring of distortion; the steps of sine and cosine are made at run time. */
typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 width_min;
    f32 width_max;
    u32 segments;
    u32 rim_alpha_first;
    u32 rim_alpha_second;
    f32 fade_start;
    f32 strength_min;
    f32 strength_max;
    f32 towards_eye;
    f32 height;
    f32 scale_up;
    f32 scale_side;
    f32 sin_step;
    f32 cos_step;
} DistortWaveConfig;

typedef struct {
    FloatRange unk_00[4];
    f32 unk_20[2];
    FloatRange lifetime;
    f32 unk_30[9];
    u32 unk_54;
    u32 unk_58;
    u32 unk_5C;
} DripConfigSlot;

typedef struct {
    f32 matrix[9];
    Vec3 center;
    f32 cosine;
    f32 radius_min;
    f32 radius_max;
    DRIPPYFIRE_Config *config;
    Vec3 drift;
    void *parent;
} DRIPPYFIRE_ConeEmitter;

/* Burning drops. */
typedef struct {
    f32 growth;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 gravity;
    f32 spin;
    u32 drop_color;
    u32 splash_color;
    f32 scale_min;
    f32 scale_max;
    u8 scale_both;
    u8 unk_2D[3];
} DRIPPYFIRE_Config;

typedef struct {
    u32 fire;
    u32 smoke;
} DRIPPYFIRE_ID;

typedef struct {
    f32 matrix[9];
    Vec3 center;
    f32 cosine;
    f32 radius_min;
    f32 radius_max;
    DUST_Config *config;
    Vec3 velocity;
    void *parent;
} DUST_ConeEmitter;

/* Dust and flame particles. */
typedef struct {
    f32 size_min;
    f32 size_max;
    f32 start_min;
    f32 start_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 drag;
    f32 spin;
    u32 color;
    f32 scale_min;
    f32 scale_max;
    u8 scale_both;
} DUST_Config;

typedef struct {
    Vec3 center;
    f32 radius_min;
    f32 radius_max;
    f32 height_min;
    f32 height_max;
    DUST_Config *config;
} DUST_SphereEmitter;

typedef struct {
    u32 unk_00[3];
    f32 unk_0C[3];
    f32 speed_min;
    f32 speed_max;
    f32 size_min;
    f32 size_max;
    f32 spin_min;
    f32 spin_max;
} EnergyChargeConfig;

typedef struct {
    f32 radius;
    f32 distance;
    s32 frames_min;
    s32 frames_max;
    f32 acceleration;
    f32 spin_min;
    f32 spin_max;
    u32 start_color;
    u32 end_color;
    f32 start_width_min;
    f32 start_width_max;
    f32 start_height_min;
    f32 start_height_max;
    f32 end_width_min;
    f32 end_width_max;
    f32 end_height_min;
    f32 end_height_max;
    u32 unk_44;
} EnergyEffectParticleEmitter;

typedef struct {
    f32 radius_min;
    f32 radius_max;
    f32 size_start;
    f32 size_end;
    u32 count_start;
    u32 count_end;
} EnergyEmitterConfig;

typedef struct {
    FloatRange fade_time;
    FloatRange length;
    FloatRange size;
    u32 color_from;
    u32 color_to;
} EnergyFieldConfig;

typedef struct {
    f32 start_width_min;
    f32 start_width_max;
    f32 end_width_min;
    f32 end_width_max;
    f32 start_height_min;
    f32 start_height_max;
    f32 end_height_min;
    f32 end_height_max;
    f32 speed;
    u32 start_color;
    u32 end_color;
    f32 radius;
    f32 height;
    f32 unk_34[2];
    f32 spin_min;
    f32 spin_max;
    s32 frames_min;
    s32 frames_max;
    u32 unk_4C;
} EnergySpiralParticleEmitter;

typedef struct {
    u32 smoke;
    u32 cloud;
    u32 trail;
    u32 glare;
} ExplosionColorConfig;

typedef struct {
    f32 speed_min;
    f32 speed_max;
    f32 smoke_size_min;
    f32 smoke_size_max;
    f32 smoke_drag;
    f32 smoke_gravity;
    f32 smoke_life_min;
    f32 smoke_life_max;
    f32 smoke_fade;
    u32 smoke_interval;
    u8 smoke_on;
    u8 unk_29[3];
    f32 flash_size_min;
    f32 flash_size_max;
    f32 flash_life;
    f32 flash_fade;
    f32 flash_radius;
    f32 flash_drag;
    u32 flash_interval;
    u8 flash_on;
    u8 flash_delay;
    u8 unk_4A[2];
    f32 trail_speed;
    f32 trail_distance;
    f32 trail_width;
    f32 trail_life;
    u32 trail_interval;
    u8 trail_on;
    u8 unk_61[3];
    f32 dust_rise_min;
    f32 dust_rise_max;
    f32 dust_size;
    f32 dust_life;
    f32 dust_fade;
    u32 dust_color;
    u32 dust_interval;
    u8 dust_on;
    u8 unk_81[3];
    f32 glare_size;
    f32 glare_growth;
    f32 glare_life;
    f32 glare_fade;
    u8 glare_on;
    u8 unk_95[3];
    u32 passes;
    u8 trail_flag;
    u8 unk_9D[3];
} ExplosionConfig;

typedef struct {
    f32 unk_00[6];
    u32 unk_18[4];
    f32 unk_28;
    u32 count;
} FireCardConfig;

typedef struct {
    FireCardConfig config;
    u8 unk_30[8];
} FireCardConfigSlot;

/* Sparks that come out of a sphere. */
typedef struct {
    f32 unk_00[9];
    u32 color;
} FirecrackerSparkRanges;

typedef struct {
    f32 unk_00[10];
    u32 color;
} FirecrackerStreakRanges;

typedef struct {
    f32 unk_00[6];
    u32 color;
    f32 unk_1C[6];
} FirecrackerBlastRanges;

typedef struct {
    f32 unk_00[6];
    u32 unk_18;
} FirecrackerBlastFlags;

typedef struct {
    f32 unk_00[3];
    u32 colors[2];
    s32 unk_14;
    f32 unk_18;
} FirecrackerFlash;

/* A built-in effect of sparks, streaks and a blast. */
typedef struct {
    f32 life;
    f32 spark_rate;
    f32 spark_radius[2];
    FirecrackerSparkRanges sparks;
    f32 streak_rate;
    f32 streak_radius[2];
    FirecrackerStreakRanges streaks;
    f32 blast_rate;
    f32 blast_radius[2];
    FirecrackerBlastRanges blast;
    FirecrackerBlastFlags blast_flags;
    FirecrackerFlash flash;
    u32 unk_E8[12];
} FIRECRACKER_NoSmokeConfig;

typedef struct {
    f32 unk_00[10];
    u32 color;
    f32 unk_2C[3];
} FirecrackerSmokeRanges;

/* A built-in effect of sparks, streaks and smoke. */
typedef struct {
    f32 life;
    f32 spark_rate;
    f32 spark_radius[2];
    FirecrackerSparkRanges sparks;
    f32 streak_rate;
    f32 streak_radius[2];
    FirecrackerStreakRanges streaks;
    f32 smoke_rate;
    f32 smoke_radius[2];
    f32 unk_7C;
    FirecrackerSmokeRanges smoke;
    f32 smoke_motion[7];
    FirecrackerFlash flash;
    u32 unk_F0[12];
} FIRECRACKER_SortedConfig;

/* A built-in effect that leaves sparks, streaks and smoke along a path. */
typedef struct {
    f32 min_length;
    f32 spark_rate;
    f32 spark_size[4];
    FirecrackerSparkRanges sparks;
    f32 spark_step;
    f32 streak_rate;
    f32 streak_size[4];
    FirecrackerStreakRanges streaks;
    f32 streak_step;
    f32 smoke_rate;
    f32 smoke_radius[2];
    f32 unk_94;
    FirecrackerSmokeRanges smoke;
    f32 smoke_motion[7];
    f32 smoke_step;
    FirecrackerFlash glow;
    u32 unk_10C[11];
} FIRECRACKER_SortedTrailConfig;

typedef struct {
    f32 size_min;
    f32 size_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 opacity;
    f32 ambient;
    f32 darkest;
    f32 diffuse;
    u32 color;
    Vec3 light;
} FireSmokeConfig;

typedef struct {
    f32 lift;
    f32 drag;
    f32 fire_start;
    f32 fire_end;
    f32 smoke_start;
    f32 smoke_end;
    f32 fade_rate;
} FireSmokeMotion;

typedef struct {
    FireSmokeMotion motion;
    u32 unk_1C;
} FireSmokeMotionSlot;

typedef struct {
    f32 duration;
    f32 size_start;
    f32 size_end;
    u32 color_start;
    u32 color_end;
    s32 depth_offset;
    f32 hold;
    f32 rate;
    f32 size;
    f32 size_range;
    f32 red;
    f32 red_range;
    f32 green;
    f32 green_range;
    f32 blue;
    f32 blue_range;
    f32 alpha_range;
    f32 fade_scale;
} FLASH_EmitterConfig;

typedef struct {
    Vec3 center;
    f32 radius_min;
    f32 radius_max;
    f32 unk_14;
    f32 section;
    FlingyGooConfig *config;
} FlingyGoo_SphereSectionEmitter;

typedef struct {
    f32 size_min;
    f32 size_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    s32 unk_24;
} FlingyGooConfig;

typedef struct {
    GENPAR_FlyingCarJetsConfig *config;
    Vec3 *position;
    Vec3 *velocity;
    u32 unk_0C;
} FlyingCarJetEmitter;

typedef struct {
    f32 width_min;
    f32 width_max;
    f32 brightness_min;
    f32 brightness_max;
    f32 length_min;
    f32 length_max;
    u32 color;
    f32 life;
    f32 unk_20;
    f32 unk_24;
    f32 alpha;
} GCSPAR_StreckEmitterConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 start_scale;
    f32 end_scale;
    u32 color;
    f32 pitch_min;
    f32 pitch_max;
    f32 unk_24;
    f32 life_step;
    f32 size_step;
    f32 scale_range;
    u32 rgb;
    f32 alpha;
    f32 pitch_step;
} GENPAR_AppearPuffConfig;

typedef struct {
    f32 life;
    f32 size_min;
    f32 size_max;
    f32 unk_0C;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 lift;
    f32 decay;
    f32 size_step;
    u32 color_rgb;
    f32 color_alpha;
    f32 speed_step;
    f32 pitch_step;
} GENPAR_BoatSprayConfig;

typedef struct {
    f32 duration;
    f32 unk_04;
    f32 unk_08;
    f32 decay;
} GENPAR_BoltShineConfig;

typedef struct {
    f32 duration;
    f32 fade_start;
    f32 size_start;
    f32 size_end;
    u32 color;
    f32 gravity;
    f32 decay;
    f32 growth;
    f32 fade_rate;
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
} GENPAR_BoltTrailConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 unk_10;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 spin_min;
    f32 spin_max;
    f32 unk_28;
    f32 life_step;
    f32 size_step;
    u32 color_alpha;
    f32 color_red;
    f32 color_green;
    f32 color_blue;
    f32 speed_step;
    f32 spin_step;
} GENPAR_ClankRocketBootConfig;

typedef struct {
    GENPAR_ClankRocketBootConfig config;
    u8 unk_4C[4];
} GENPAR_ClankRocketBootConfigSlot;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 unk_10;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 spin_min;
    f32 spin_max;
    f32 unk_28;
    f32 life_scale;
    f32 size_scale;
    u32 alpha;
    f32 red;
    f32 green;
    f32 blue;
    f32 speed_scale;
    f32 spin_scale;
} GENPAR_ClankRocketKickConfig;

typedef struct {
    GENPAR_ClankRocketKickConfig config;
    u8 unk_4C[4];
} GENPAR_ClankRocketKickConfigSlot;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 scale_start;
    f32 scale_end;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 lift;
    f32 unk_30;
    f32 life_step;
    f32 size_step;
    f32 scale_range;
    u32 rgb;
    f32 alpha;
    f32 speed_step;
    f32 pitch_step;
} GENPAR_ClankSmokeGrenadeConfig;

typedef struct {
    f32 life;
    f32 fade_start;
    f32 unk_08;
    f32 unk_0C;
    u32 color;
    f32 spin_min;
    f32 spin_max;
    f32 decay;
    f32 unk_20;
    f32 fade_rate;
    u32 rgb;
    f32 alpha;
    f32 spin_step;
} GENPAR_CrateSmokeCenterConfig;

typedef struct {
    f32 life;
    f32 size_min;
    f32 size_max;
    f32 fade_start;
    f32 start_scale;
    f32 end_scale;
    u32 color;
    f32 spin_min;
    f32 spin_max;
    f32 unk_24;
    f32 decay;
    f32 size_step;
    f32 scale_range;
    f32 fade_rate;
    u32 rgb;
    f32 alpha;
    f32 spin_step;
} GENPAR_CrateSmokeOuterConfig;

typedef struct {
    GENPAR_CrateSmokeOuterConfig config;
    u8 unk_44[4];
} GENPAR_CrateSmokeOuterConfigSlot;

typedef struct {
    f32 life;
    f32 start_size;
    f32 end_size;
    f32 unk_0C;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 spin_min;
    f32 spin_max;
    u32 unk_24;
    f32 decay;
    f32 size_step;
    u32 rgb;
    f32 alpha;
    f32 speed_step;
    f32 spin_step;
} GENPAR_DamSprayConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 scale_min;
    f32 scale_max;
    f32 unk_10;
    u32 color_min;
    u32 color_max;
    f32 life_scale;
    f32 scale_scale;
    u32 rgb;
    f32 alpha;
    u32 unk_2C;
} GENPAR_FireBaseConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 spin_min;
    f32 spin_max;
    f32 size;
    u32 color;
    f32 rise_min;
    f32 rise_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 life_scale;
    f32 spin_scale;
    u32 rgb;
    f32 alpha;
    f32 rise_scale;
    f32 pitch_scale;
} GENPAR_FireConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 hold;
    f32 unk_14;
    u32 color_min;
    u32 color_max;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 life_scale;
    f32 size_scale;
    f32 fade_scale;
    u32 rgb;
    f32 alpha;
    f32 speed_scale;
    f32 pitch_scale;
    u32 unk_4C;
} GENPAR_FireLineSmokeConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 scale_end;
    f32 scale_start;
    u32 color_min;
    u32 color_max;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 unk_30;
    f32 life_step;
    f32 size_step;
    f32 scale_range;
    u32 color_rgb;
    f32 color_alpha;
    f32 speed_step;
    f32 pitch_step;
} GENPAR_FlameWallFireConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 unk_10;
    u32 color_low;
    u32 color_high;
    f32 unk_1C;
    f32 unk_20;
    f32 speed_min;
    f32 speed_max;
    u32 unk_2C;
    f32 life_step;
    f32 size_step;
    u32 rgb;
    f32 alpha;
    f32 unk_40;
    f32 speed_step;
} GENPAR_FlyingCarJetsConfig;

typedef struct {
    f32 life;
    f32 unk_04;
    u32 color;
    f32 decay;
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
} GENPAR_ForceGateTrailConfig;

/* A trail; the decay and the split color are made at run time. */
typedef struct {
    f32 life;
    f32 size;
    u32 color;
    f32 decay;
    u32 rgb;
    f32 alpha;
} GENPAR_GCS_PickupTrailConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 unk_10;
    f32 unk_14;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 life_scale;
    f32 size_scale;
    u32 unk_34[3];
    f32 speed_scale;
    f32 pitch_scale;
} GENPAR_HoverCarDustConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 unk_10;
    f32 unk_14;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 life_scale;
    f32 size_scale;
    u32 unk_2C[3];
    f32 speed_scale;
    u32 unk_3C;
} GENPAR_HoverCarJetConfig;

typedef struct {
    f32 life;
    f32 size_min;
    f32 size_max;
    f32 unk_0C;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 decay;
    f32 size_step;
    u32 color_rgb;
    f32 color_alpha;
    f32 speed_step;
    f32 pitch_step;
    u32 unk_3C;
} GENPAR_KingpinCaneFireConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 spin_min;
    f32 spin_max;
    f32 unk_10;
    u32 color_min;
    u32 color_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 life_scale;
    f32 spin_scale;
    f32 color[4];
    f32 pitch_scale;
} GENPAR_MobyBoneGlowConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 hold;
    f32 unk_14;
    f32 unk_18;
    u32 color_min;
    u32 color_max;
    f32 speed_min;
    f32 speed_max;
    f32 spin_min;
    f32 spin_max;
    f32 life_scale;
    f32 size_scale;
    f32 unk_3C;
    f32 fade_scale;
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
    f32 speed_scale;
    f32 spin_scale;
    u32 unk_5C;
} GENPAR_MobyFlameFireConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 hold;
    f32 unk_14;
    u32 color_min;
    u32 color_max;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 life_scale;
    f32 size_scale;
    f32 fade_scale;
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
    f32 speed_scale;
    f32 pitch_scale;
    u32 unk_54;
} GENPAR_PlasmaWhipFireConfig;

typedef struct {
    f32 life;
    f32 end_size;
    f32 start_size;
    u32 color;
    f32 pitch_min;
    f32 pitch_max;
    f32 decay;
    f32 size_scale;
    u32 rgb;
    f32 alpha;
    f32 pitch_step;
    u32 unk_2C;
} GENPAR_QwarkBlasterSmokeRingConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 spin_min;
    f32 spin_max;
    f32 unk_10;
    f32 unk_14;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 unk_2C;
    f32 life_step;
    f32 spin_step;
    f32 unk_38;
    f32 color_values[4];
    f32 speed_step;
    f32 pitch_step;
} GENPAR_QwarkRocketConfig;

typedef struct {
    GENPAR_QwarkRocketConfig config;
    u32 unk_54;
} GENPAR_QwarkRocketConfigSlot;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 fade_start;
    f32 start_scale;
    f32 end_scale;
    u32 color_min;
    u32 color_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 life_step;
    f32 size_step;
    f32 scale_range;
    f32 fade_rate;
    u32 rgb;
    f32 alpha;
    f32 pitch_step;
} GENPAR_SmokeTrailConfig;

typedef struct {
    f32 life;
    f32 size_min;
    f32 size_max;
    f32 unk_0C;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 gravity;
    u32 rows;
    u32 columns;
    f32 decay;
    f32 size_step;
    f32 speed_step;
} GENPAR_SnowboardClumpConfig;

typedef struct {
    GENPAR_SnowboardClumpConfig config;
    u32 unk_34;
} GENPAR_SnowboardClumpConfigSlot;

typedef struct {
    f32 life;
    f32 size_min;
    f32 size_max;
    f32 unk_0C;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    u32 unk_24;
    f32 decay;
    f32 size_step;
    u32 rgb;
    f32 alpha;
    f32 speed_step;
    f32 pitch_step;
} GENPAR_SnowboardSprayConfig;

typedef struct {
    f32 life;
    f32 size_min;
    f32 size_max;
    f32 unk_0C;
    u32 unk_10;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 lift;
    f32 decay;
    f32 size_step;
    f32 speed_step;
    f32 pitch_step;
} GENPAR_SnowConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 unk_10;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 life_step;
    f32 size_step;
    f32 unk_28;
    f32 unk_2C;
    f32 speed_step;
    u32 unk_34;
} GENPAR_TorpedoAirConfig;

typedef struct {
    f32 life;
    f32 unk_04;
    u32 color;
    f32 pitch_min;
    f32 pitch_max;
    f32 decay;
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
    f32 pitch_step;
} GENPAR_UVColorRotConfig;

typedef struct {
    GENPAR_UVColorRotConfig config;
    u32 unk_2C;
} GENPAR_UVColorRotConfigSlot;

/* Flying particles; the steps and the split color are made at run time. */
typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 fade_start;
    f32 scale_end;
    f32 scale_start;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 spin_min;
    f32 spin_max;
    f32 life_step;
    f32 size_step;
    f32 scale_range;
    f32 fade_rate;
    u32 rgb;
    f32 alpha;
    f32 speed_step;
    f32 spin_step;
} GENPAR_UVColorRotVelConfig;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 fade_start;
    f32 scale_end;
    f32 scale_start;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 spin_min;
    f32 spin_max;
    f32 gravity;
    f32 life_step;
    f32 size_step;
    f32 scale_range;
    f32 fade_rate;
    u32 rgb;
    f32 alpha;
    f32 speed_step;
    f32 spin_step;
} GENPAR_UVColorRotVelGravConfig;

typedef struct {
    GENPAR_UVColorRotVelGravConfig config;
    u32 unk_54;
} GENPAR_UVColorRotVelGravConfigSlot;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 fade_start;
    f32 scale_start;
    f32 scale_end;
    u32 color;
    f32 speed_min;
    f32 speed_max;
    f32 life_step;
    f32 size_step;
    f32 scale_range;
    f32 fade_rate;
    u32 rgb;
    f32 alpha;
    f32 speed_step;
} GENPAR_UVColorVelConfig;

typedef struct {
    f32 life;
    f32 size_min;
    f32 size_max;
    f32 unk_0C;
    u32 color_min;
    u32 color_max;
    f32 speed_min;
    f32 speed_max;
    f32 pitch_min;
    f32 pitch_max;
    f32 gravity;
    f32 decay;
    f32 size_step;
    u32 color_rgb;
    f32 color_alpha;
    f32 speed_step;
    f32 pitch_step;
} GENPAR_WhirlpoolSplashConfig;

typedef struct {
    GENPAR_WhirlpoolSplashConfig config;
    u32 unk_44;
} GENPAR_WhirlpoolSplashConfigSlot;

typedef struct {
    u32 unk_00;
    void *shrapnel;
    u8 smoke;
    u8 unk_09[3];
    u32 unk_0C;
} GooShrapnelConfig;

typedef struct {
    f32 tilt_min;
    f32 tilt_max;
    f32 size_min;
    f32 size_max;
    f32 unk_10;
    f32 unk_14;
    f32 spread;
    f32 gravity;
    u32 color_min;
    u32 color_max;
    s32 drips_min;
    s32 drips_max;
    DECAL_CSRampConfig *decal;
    InkFallConfig *fall;
    InkDripConfig *drip;
    u8 unk_3C[4];
} InkBlobConfig;

typedef struct {
    f32 tilt_min;
    f32 tilt_max;
    f32 size_min;
    f32 size_max;
    f32 gravity;
    f32 spread_min;
    f32 spread_max;
    f32 speed_min;
    f32 speed_max;
    u32 color_min;
    u32 color_max;
    DECAL_CSRampConfig *decal;
} InkDripConfig;

typedef struct {
    f32 speed_min;
    f32 speed_max;
    f32 length_min;
    f32 length_max;
} InkFallConfig;

typedef struct {
    f32 unk_00[6];
    u32 colors[4];
    f32 unk_28;
    u32 unk_2C[16];
} KABOOM_ChuteConfig;

typedef struct {
    f32 width_min;
    f32 width_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 bright_min;
    f32 bright_max;
    f32 fall;
    f32 unk_24;
    u32 color;
} STREAK_Config;

typedef struct {
    f32 life;
    f32 chute_rate;
    f32 chute_radius_min;
    f32 chute_radius_max;
    KABOOM_ChuteConfig chute;
    f32 streak_rate;
    f32 streak_radius_min;
    f32 streak_radius_max;
    STREAK_Config streak;
    f32 spark_rate;
    f32 spark_radius_min;
    f32 spark_radius_max;
    STREAK_Config spark;
    f32 smoke_rate;
    f32 smoke_radius_min;
    f32 smoke_radius_max;
    FireSmokeConfig smoke;
    FireSmokeMotion smoke_motion;
    u32 flash_color;
    f32 unk_150;
} KABOOM_Config;

typedef struct {
    KABOOM_Config config;
    u8 unk_154[4];
} KABOOM_ConfigSlot;

typedef struct {
    u32 time_min;
    u32 time_max;
    Matrix matrix;
    f32 angle_min;
    f32 angle_max;
    f32 length_min;
    f32 length_max;
    u32 branches_min;
    u32 branches_max;
    u32 depth_min;
    u32 depth_max;
    f32 width;
    f32 side_noise;
    f32 along_noise;
    u32 color;
} LightningTreeConfig;

typedef struct {
    f32 life;
    f32 unk_04;
    f32 speed_min;
    f32 speed_max;
    f32 cone_cosine;
    f32 spin_min;
    f32 spin_max;
    f32 sink_delay;
    f32 sink_gravity;
    f32 unk_24;
    BALLPHYSICS_Config physics;
    u8 unk_7C[4];
} LWSHRAPNEL_Config;

/* Functions that shrapnel calls. */
typedef struct {
    void *on_bounce;
    u32 unk_04;
} LWSHRAPNEL_VTable;

/* The bones of a body glow in colors that change. */
typedef struct {
    u32 duration;
    u32 *min_colors;
    u32 *max_colors;
    u32 color_count;
    u32 color_interval;
    f32 unk_14;
    s32 unk_18;
    u32 bone_count;
} MobyBoneGlowConfig;

/* A spiral of smoke that hides a body. */
typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 spin_step_min;
    f32 spin_step_max;
    f32 orbit_step_min;
    f32 orbit_step_max;
    f32 radius_step_min;
    f32 radius_step_max;
    u32 color;
    u32 fade_color;
    f32 radius;
    f32 max_height;
} NinjaSmokeSpiralConfig;

typedef struct {
    f32 size_min;
    f32 size_max;
    f32 start_min;
    f32 start_max;
    f32 fade_time;
    f32 grow_time;
    f32 unk_18;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 unk_2C;
    f32 spin_min;
    f32 spin_max;
    f32 turn_min;
    f32 turn_max;
    u32 color;
    f32 scale_min;
    f32 scale_max;
    f32 unk_4C;
} PESTICIDE_Config;

typedef struct {
    GENPAR_PlasmaWhipFireConfig *by_level[8];
} PlasmaWhipFireTable;

typedef struct {
    void *matrix;
    f32 angle;
    SmokeConfig *config;
    u32 unk_0C;
} SmokeConeEmitter;

/* Smoke that leaves a cone. */
typedef struct {
    u32 start_color_min;
    u32 start_color_max;
    u32 end_color_min;
    u32 end_color_max;
    u32 life_min;
    u32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 start_size_min;
    f32 start_size_max;
    f32 end_size_min;
    f32 end_size_max;
    f32 unk_30;
    f32 spin_max;
    f32 drag_min;
    f32 drag_max;
} SmokeConfig;

/* Sparks that leave a cone. */
typedef struct {
    f32 width_min;
    f32 width_max;
    f32 life_min;
    f32 life_max;
    f32 speed_min;
    f32 speed_max;
    f32 unk_18;
    f32 length_min;
    f32 length_max;
    u32 color;
} SPARK_Config;

typedef struct {
    Vec3 center;
    f32 radius;
    f32 unk_10;
    f32 height_min;
    f32 height_max;
    f32 unk_1C;
    SPARK_Config *config;
    u32 unk_24;
} SPARK_SphereSectionEmitter;

typedef struct {
    f32 life_min;
    f32 life_max;
    f32 size_min;
    f32 size_max;
    f32 speed_min;
    f32 speed_max;
    f32 unk_18;
    f32 unk_1C;
    u32 first_color;
    u32 second_color;
    f32 fade_start;
    f32 unk_2C;
} SparkleConfig;

typedef struct {
    FloatRange life;
    FloatRange speed;
    FloatRange size;
    FloatRange spin;
    FloatRange drag;
    FloatRange weight;
    FloatRange angle;
    u32 color_from;
    u32 color_to;
} SporesplosionConfig;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 radius;
    f32 speed_min;
    f32 speed_max;
    f32 start_size_min;
    f32 start_size_max;
    f32 end_size_min;
    f32 end_size_max;
    f32 turn_min;
    f32 turn_max;
    f32 unk_2C;
    f32 unk_30;
    f32 life_min;
    f32 life_max;
    f32 fade_part;
    u32 color_from;
    u32 color_to;
    s32 count_min;
    s32 count_max;
} SpriteEmitParams;

/* Sprites that lie flat on a surface. */
typedef struct {
    f32 gravity;
    f32 radius;
    f32 speed_min;
    f32 speed_max;
    f32 start_size_min;
    f32 start_size_max;
    f32 end_size_min;
    f32 end_size_max;
    f32 angle_min;
    f32 angle_max;
    f32 spin_min;
    f32 spin_max;
    f32 life_min;
    f32 life_max;
    u32 color_min;
    u32 color_max;
    s32 count_min;
    s32 count_max;
} SpriteFlatEmitParams;

typedef struct {
    Vec3 center;
    f32 radius_min;
    f32 radius_max;
    Vec3 axis;
    f32 min_cosine;
    STREAK_Config *config;
} STREAK_ConeEmitter;

/* A streak setting and the zeros that align the object after it. */
typedef struct {
    STREAK_Config config;
    u8 unk_2C[4];
} STREAK_ConfigSlot;

typedef struct {
    Vec3 center;
    f32 radius_min;
    f32 radius_max;
    STREAK_Config *config;
} STREAK_SphereEmitter;

typedef struct {
    f32 duration;
    u32 color_start;
    u32 color_end;
    f32 width;
    f32 hold;
    f32 frame_count;
    f32 card_size;
    u32 card_color;
    u32 card_texture;
    u8 random_direction;
    u8 unk_25[3];
    f32 rate;
    f32 fade_scale;
    f32 frame_width;
} WalloperWisp_EmitterConfig;

typedef struct {
    WalloperWisp_EmitterConfig config;
    u8 unk_34[4];
} WalloperWisp_EmitterConfigSlot;

typedef struct {
    f32 size_min;
    f32 size_max;
    f32 fade_in_min;
    f32 fade_in_max;
    f32 fade_out_min;
    f32 fade_out_max;
    u32 first_color;
    u32 last_color;
} WaterSpoutQuadConfig;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 size_min;
    f32 size_max;
    f32 fade_in_min;
    f32 fade_in_max;
    f32 fade_out_min;
    f32 fade_out_max;
    u32 first_color;
    u32 last_color;
} WaterSpoutStreakConfig;

typedef struct {
    Vec3 center;
    f32 life_min;
    f32 life_max;
    f32 spread;
    Vec3 velocity_from;
    Vec3 velocity_to;
} XPAR_ShimmerParticleEmitter;
