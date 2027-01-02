/* Settings of the other effects: lines, ribbons, lights, noises, and what an effect does to an object. */

typedef struct {
    u32 life;
    s32 color;
    f32 radius;
    f32 damage;
} AcidFoodSplashConfig;

/* A noise that enemies can hear. */
typedef struct {
    f32 loudness;
    f32 near_distance;
    f32 far_distance;
    f32 duration;
    u32 flags;
    u8 timed;
} AudioEventParams;

typedef struct {
    s32 lifetime;
    u32 duration;
} ContagiousChargeConfig;

typedef struct {
    f32 start_radius;
    f32 end_radius;
    f32 length;
    u32 sides;
    f32 spin_speed;
    f32 spin;
    s32 scroll_speed;
    s32 scroll;
    u32 start_color;
    u32 end_color;
} Cylinder_Config;

/* A laser in the dust: width, on and off times and scrolling. */
typedef struct {
    f32 width;
    s32 unk_04;
    u32 unk_08;
    f32 on_time_min;
    f32 on_time_max;
    f32 off_time_min;
    f32 off_time_max;
    f32 scroll_speed;
    f32 texture_length;
    s32 fade_step;
} DustyLaserConfig;

typedef struct {
    u32 segment_count;
    f32 unk_04;
    f32 side_offset;
    f32 forward_offset;
    s32 system;
    f32 delay;
    f32 start_time;
    f32 end_time;
    s32 start_mode;
    s32 end_mode;
    u32 color;
    f32 unk_2C[6];
} Electric_Config;

/* A bolt setting and the zeros that align the object after it. */
typedef struct {
    Electric_Config config;
    u8 unk_44[4];
} Electric_ConfigSlot;

typedef struct {
    f32 width;
    f32 life_min;
    f32 life_max;
    f32 unk_0C[4];
    f32 unk_1C;
    f32 unk_20;
    u32 unk_24;
} ElectricLineConfig;

typedef struct {
    Vec3 origin;
    Vec3 axis;
    Vec3 side;
    f32 length;
    f32 start_radius_min;
    f32 start_radius_max;
    f32 end_radius_min;
    f32 end_radius_max;
} ElectricLineCylinderParams;

typedef struct {
    f32 distance;
    f32 end_size;
    f32 start_size;
    f32 step;
    f32 fade_start;
    f32 curve[4];
    u32 unk_24;
} EngineRing_Config;

typedef struct {
    u32 unk_00;
    f32 width;
    f32 height;
    f32 length;
    f32 inverse_size[3];
} FlashlightParams;

typedef struct {
    u32 duration;
    s32 text;
    f32 height;
    u32 color;
} FloatUpTextConfig;

typedef struct {
    u32 color;
    f32 width;
    f32 height;
    u32 bone;
} ForceRopeConfig;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    f32 density;
    f32 unk_14;
    f32 unk_18;
} GodRay_Params;

typedef struct {
    GodRay_Params params;
    u8 unk_1C[4];
} GodRay_ParamsSlot;

typedef struct {
    u32 color;
    u32 highlight_color;
    s32 puddle_color;
    f32 scale;
    s32 active;
    u8 type;
    u8 unk_15[3];
} GooSplashConfig;

typedef struct {
    f32 length;
    f32 spread;
    f32 wide_spread;
    f32 unk_0C[3];
    s32 unk_18[3];
    u32 unk_24[3];
    f32 unk_30;
    s32 texture;
    s32 wide_texture;
    f32 width_min;
    f32 width_max;
    f32 offset;
    f32 life_min;
    f32 life_max;
    f32 width_scale;
    u32 color;
    u32 wide_color;
    u32 user_data;
    u32 wide_user_data;
} HEALTHUP_FX;

typedef struct {
    Vec3 offset;
    f32 unk_0C;
} HealthupEffectOffset;

typedef struct {
    u32 duration;
    f32 scale;
} IceShardsConfig;

typedef struct {
    s32 duration;
    f32 scale;
} LightningStormConfig;

/* One line of a beam. */
typedef struct {
    f32 width;
    u32 color;
    f32 joint_density;
    f32 texture_step;
    f32 scroll_speed;
} Line_Params;

typedef struct {
    Line_Params params;
    u8 unk_14[4];
} Line_ParamsSlot;

typedef struct {
    u32 duration;
    f32 unk_04;
    s32 spread_interval;
    f32 spread_range;
    u32 unk_10;
} MobyFlameConfig;

/* A flame setting and the zeros that align the object after it. */
typedef struct {
    MobyFlameConfig config;
    u8 unk_14[4];
} MobyFlameConfigSlot;

typedef struct {
    s32 system;
    GENPAR_MobyFlameFireConfig *config;
    f32 max_rate;
    f32 min_rate;
} MobyFlameFire;

typedef struct {
    MobyFlameFire fires[2];
    s32 firecracker;
} MobyFlameEffect;

/* A flame effect and the zeros that align the object after it. */
typedef struct {
    MobyFlameEffect effect;
    u8 unk_24[4];
} MobyFlameEffectSlot;

typedef struct {
    MobyFlameEffect *by_level[8];
} MobyFlameEffectTable;

typedef struct {
    f32 fade_in_rate;
    f32 hold_rate;
    f32 fade_out_rate;
    u8 unk_0C[4];
} MobyFlashParams;

/* Glow cards on the joints of an object. */
typedef struct {
    u32 count;
    f32 size_min;
    f32 size_max;
    u32 color;
    u32 range_min;
    u32 range_max;
    f32 unk_18;
    f32 unk_1C;
    u32 *excluded_joints;
    u32 excluded_joint_count;
} MobyGlowParams;

typedef struct {
    u32 duration;
    f32 damage;
    s32 strength;
    u32 gadget;
    void *player;
} MobyPoisonConfig;

/* Electric arcs on an object. */
typedef struct {
    s32 duration;
    f32 width;
    f32 width_noise;
    f32 radius;
    s32 interval_min;
    s32 interval_max;
    u32 color;
    s32 *bones;
} MobyShockedConfig;

/* A flat trail behind a moving point. */
typedef struct {
    f32 life;
    f32 start_width;
    f32 end_width;
    u32 start_color;
    u32 end_color;
    f32 v_start;
    f32 v_end;
    f32 u_start;
    f32 u_end;
    f32 bias;
} RIBBON_Linear2DSettings;

typedef struct {
    f32 unk_00;
    f32 start_width;
    f32 end_width;
    u32 start_color;
    u32 end_color;
    f32 v_scale;
    f32 u_start;
    f32 u_end;
    f32 bias;
    f32 camera_pull;
} RIBBON_LinearSettings;

typedef struct {
    s32 tip;
    s32 unk_04;
    s32 end;
} RibBones;

typedef struct {
    Line_Params lines[2];
} SecurityLaserBeamConfig;

typedef struct {
    f32 width;
    u32 unk_04;
    u32 color;
    f32 on_time_min;
    f32 on_time_max;
    f32 off_time_min;
    f32 off_time_max;
    f32 scroll_speed;
    f32 texture_length;
} SecurityLaserDustConfig;

/* Cards at the end of a laser beam. */
typedef struct {
    f32 core_size;
    u32 core_color;
    u32 outer_card_count;
    f32 outer_size;
    u32 outer_color;
    s32 texture;
} SecurityLaserEndBurstConfig;

typedef struct {
    Line_Params lines[2];
    SecurityLaserDustConfig dust;
    SecurityLaserEndBurstConfig end_burst;
} SecurityLaserParams;

typedef struct {
    SecurityLaserParams params;
    u8 unk_64[4];
} SecurityLaserParamsSlot;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 duration;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    s32 speed_min;
    s32 speed_max;
    u32 color;
    f32 blend_min;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
} ShockwaveParams;

typedef struct {
    f32 time;
    f32 special_rate;
    f32 rate;
} SlowMotionDamageData;

typedef struct {
    u32 life;
    f32 rate;
} SoapSplashConfig;

/* A ring of water drops. */
typedef struct {
    f32 size;
    f32 angle_min;
    f32 angle_max;
    f32 speed_min;
    f32 speed_max;
    f32 gravity;
} SplashParams;

/* Cone, color and length of a spotlight. */
typedef struct {
    f32 tangent;
    f32 cosine;
    f32 sine;
    u32 color;
    s32 unk_10;
    f32 max_length;
    f32 margin;
    s32 unk_1C;
} SpotlightParams;

typedef struct {
    s32 unk_00;
    s32 shape;
    f32 radius;
    f32 height;
    f32 density;
    f32 unk_14;
    f32 count;
    f32 cap_share;
} TangleGrowthConfig;

/* Duration and ring heights of a teleport effect. */
typedef struct {
    u32 duration;
    f32 start;
    f32 end;
    f32 height;
} TeleportConfig;

typedef struct {
    Line_Params lines[3];
    u32 unk_3C;
} ThreeBeamLines;

/* The letters over a sleeper. */
typedef struct {
    f32 scale;
    f32 unk_04;
    f32 unk_08;
    f32 hold_time;
    f32 fade_in_step;
    f32 fade_out_step;
    f32 angle;
    u8 unk_1C;
    u8 unk_1D[3];
} Zzz_Config;
