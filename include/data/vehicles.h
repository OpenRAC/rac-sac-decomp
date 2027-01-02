/* Vehicles and their drivers. */

typedef struct {
    f32 start;
    f32 end;
} AnimationTimeRange;

typedef struct {
    RIBBON_LinearSettings *ribbon;
    Vec3 offset;
} BoatTrailConfig;

typedef struct {
    f32 up_stiffness;
    f32 up_damping;
    f32 speed_stiffness;
    f32 impulse_stiffness;
    f32 yaw_stiffness;
    f32 turn_max;
    f32 speed_damping;
    f32 impulse_damping;
    f32 yaw_damping;
    f32 radius;
    f32 hover_height;
    f32 ray_offset;
    f32 ray_length;
    f32 snap_height;
    f32 unk_38;
    s32 slide_count_max;
    u32 collision_flags;
    s32 excluded_flags;
    void *resolve_collision;
    f32 inverse_slide_count;
} VehicleConfig;

typedef struct {
    f32 distance;
    f32 height;
    f32 look_up;
    f32 tunnel_distance;
    f32 tunnel_height;
    f32 tunnel_look_up;
    f32 target_offset;
    f32 stiffness;
    f32 damping;
    f32 snap_distance_squared;
    f32 azimuth_time;
} VehicleCameraConfig;

typedef struct {
    VehicleConfig vehicle;
    VehicleCameraConfig camera;
    f32 unk_7C[3];
} ClankVehicleConfig;

typedef struct {
    f32 range;
    f32 angle;
    f32 unk_08;
    f32 sine;
    f32 cosine;
    u32 unk_14;
} ClankVehicleHoverAutoAimConfig;

typedef struct {
    VehicleConfig vehicle;
    VehicleCameraConfig camera;
    f32 unk_7C;
    f32 gravity;
    f32 jump_speed;
    s32 shot_count;
    void *fire;
    s32 single_torpedo_text;
    s32 torpedoes_text;
} ClankVehicleHoverConfig;

/* Exhaust of one engine: where, where to, and the ranges of its particles. */
typedef struct {
    Vec3 position;
    Vec3 jitter;
    Vec3 direction;
    f32 speed_min;
    f32 speed_max;
    f32 start_size_min;
    f32 start_size_max;
    f32 end_size_min;
    f32 end_size_max;
    u32 start_color_from;
    u32 start_color_to;
    u32 end_color_from;
    u32 end_color_to;
    f32 life_min;
    f32 life_max;
    s32 period;
    s32 multiplier;
    s32 delay;
    f32 spin_min;
    f32 spin_max;
    Matrix *matrix;
    f32 camera_offset;
    f32 bounce;
    u8 unk_74[12];
} EnginePart;

typedef struct {
    s32 count;
    u32 attacks;
    u8 keeps_sides;
    HorizontalOffset *offsets;
} FormationShape;

/* A bone that an engine flame comes out of; the matrix is set every frame. */
typedef struct {
    u32 bone;
    s32 unk_04;
    Matrix matrix;
} RatchetShipExhaust_JointStorage;

typedef struct {
    Vec3 offset;
    f32 full_speed;
    f32 min_speed;
    f32 spray_rate;
    f32 clump_rate;
    f32 min_opening;
    f32 max_opening;
    f32 min_radius;
    f32 max_radius;
    f32 velocity_scale;
    GENPAR_SnowboardSprayConfig *spray;
    GENPAR_SnowboardClumpConfig *clump;
} SnowSprayConfig;

typedef struct {
    RIBBON_LinearSettings *ribbon;
    Vec3 offset;
} SnowTrailConfig;

typedef struct {
    f32 fade_range;
    s32 sound_count;
    f32 inverse_fade_range;
} SoundCrossfaderConfig;

typedef struct {
    SoundCrossfaderConfig config;
    u8 unk_0C[4];
} SoundCrossfaderConfigSlot;

typedef struct {
    f32 speed_range;
    f32 speed_distance;
    f32 distance_far;
    f32 distance_near;
    f32 turn_max;
    VehicleConfig *vehicle;
} VehicleEnemyConfig;

typedef struct {
    u32 form_id;
    s32 reaction;
    u8 shape;
    Vec3 offset;
    Vec3 body_size;
    Vec3 inner_size;
    Vec3 reaction_size;
    u32 unk_3C;
} VehicleObstacleConfig;
