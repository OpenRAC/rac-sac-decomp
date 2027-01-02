/* Events, fights and games of single levels. */

typedef struct {
    u32 form_id;
    u32 texture_asset;
    s32 texture;
    f32 range_squared;
    u32 idle_color;
    f32 fade_step;
    u32 active_color;
    f32 unk_1C;
    DUST_Config *first_dust;
    f32 unk_24;
    DUST_Config *second_dust;
    u32 unk_2C;
    f32 unk_30;
    u32 unk_34;
    u32 unk_38;
    f32 *unk_3C;
    u32 unk_40;
} AcidFountainFormInfo;

typedef struct {
    f32 time;
    u32 bone;
} BoneTime;

typedef struct {
    s32 atlas;
    f32 u;
    f32 v;
} CardFace;

typedef struct {
    f32 u_tiling;
    f32 v_tiling;
    f32 u_speed;
    f32 v_speed;
    f32 start_scale;
    f32 end_scale;
    f32 start_alpha;
    f32 end_alpha;
} CylinderConfig;

typedef struct {
    f32 unk_00[2];
    f32 time;
} DanceStep;

typedef struct {
    f32 unk_00;
    f32 start_width;
    f32 end_width;
    u32 start_color;
    u32 end_color;
    f32 unk_14[7];
    f32 grow_time;
    f32 fade_time;
    u32 wave_start_color;
    u32 wave_full_color;
    u32 wave_end_color;
    f32 unk_44[2];
    u32 attack_id;
    u32 enemy_id;
    u8 does_damage;
    u8 unk_55[3];
} FlatShockWave_Params;

typedef struct {
    f32 speed;
    s32 value;
    f32 rate;
    u8 keep_time;
    u8 unk_0D[3];
} GiantAnimation;

typedef struct {
    s32 attack;
    f32 distance;
    f32 target_height;
    f32 target_slope;
    f32 target_cosine;
    f32 target_distance;
} GiantComboStep;

typedef struct {
    s32 animation;
    f32 lunge_start;
    f32 lunge_end;
    f32 steer_end;
    f32 hit_start;
    f32 hit_end;
    f32 cancel_time;
    u32 bone;
    f32 radius;
    f32 blend_start;
    f32 animation_speed;
    u32 attack_id;
    s32 sound;
} GiantMeleeAttack;

typedef struct {
    GiantMeleeAttack attacks[3];
    u32 unk_9C;
} GiantMeleeAttacks;

typedef struct {
    f32 speed_min;
    f32 speed_max;
    f32 move_rate;
    f32 move_decay;
    f32 turn_limit;
    f32 turn_rate;
    f32 turn_decay;
    u32 unk_1C;
} GiantMotionSlot;

typedef struct {
    f32 side;
    f32 ahead;
} MothraShootOffset;

typedef struct {
    s32 part;
    Vec3 offset;
} MothraString;

typedef struct {
    f32 height;
    f32 width;
    f32 turn_angle;
    f32 radius;
    f32 wave_angle;
    f32 amplitude;
} MusicNoteConfig;

typedef struct {
    u8 updated;
    u8 unk_01[3];
    f32 offset;
    f32 previous;
    f32 phase;
} ObstacleBob;

/* Points for beating an enemy of a type. */
typedef struct {
    u32 enemy_type;
    s32 points;
} OperaEnemyPoints;

typedef struct {
    s32 geometry_group;
    char *intro_music;
    char *loop_music;
    void *begin;
    void *is_done;
    void *end;
    u32 player_flags;
    f32 quiet_volume;
} OperaVerse;

/* The globe of a question. */
typedef struct {
    f32 scale;
    u32 color;
    Vec2 scroll_speed;
    Vec3 position;
    u8 unk_1C[4];
} OrbnauticusConfig;

typedef struct {
    InputList *lists;
    s32 input_count;
} SectionInput;

typedef struct {
    u32 intro_animation;
    u32 *animations;
    s32 animation_count;
    u32 lose_animation;
    u32 win_animation;
    s32 first_beat;
    f32 damage;
} TimedButtonControllerSectionInfo;

/* A section and the zeros that align the object after it. */
typedef struct {
    TimedButtonControllerSectionInfo info;
    u8 unk_1C[4];
} TimedButtonControllerSectionSlot;

typedef struct {
    u32 texture;
    s32 row;
    u32 mask;
    u32 hold_texture;
} TimedButtonIcon;
