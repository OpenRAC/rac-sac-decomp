/* Weapons, gadgets and what they need. */

typedef struct {
    u32 color;
    u32 spin_color;
    f32 size;
    Vec3 offset;
} AmmoGlow;

typedef struct {
    f32 unk_00[4];
    u32 unk_10;
    u32 unk_14;
} BendyLineParams;

/* The colors and sizes of a shot at one weapon level. */
typedef struct {
    u32 glow_color;
    u32 core_color;
    f32 flash_size;
    u32 trail_head_color;
    u32 trail_tail_color;
    u32 core_head_color;
    u32 core_tail_color;
    f32 trail_width;
    f32 core_width;
    u32 streak_color;
    f32 spark_width;
    u32 spark_color;
    f32 ring_width;
    u32 ring_color;
    u32 explosion_color;
    f32 explosion_size;
    f32 explosion_growth;
    s32 has_explosion_flash;
} BlasterShotLook;

typedef struct {
    u32 button;
    u32 texture;
} ButtonIcon;

typedef struct {
    u32 unk_00[4];
    void *callback;
} CheatEntry;

typedef struct {
    s32 mode;
    f32 damage;
    s32 type;
    s32 strength;
} DamageInfo;

/* A cover that breaks, found by its model. */
typedef struct {
    u32 model;
    u32 unk_04;
    f32 unk_08;
    void *shrapnel;
    u32 unk_10;
    u32 attributes;
    u32 piece_counts[10];
    u32 sound_bank;
    u32 hit_sound;
    u32 break_sound;
} DestructibleCoverConfig;

typedef struct {
    u32 alpha;
    MobyGlowParams glow;
} DisguiseLook;

typedef struct {
    DisguiseLook looks[3];
    u8 unk_84[4];
} DisguiseLookTable;

typedef struct {
    u32 form;
    u32 other_form;
    f32 unk_08[6];
} DoorPair;

typedef struct {
    s32 animation;
    f32 start_time;
    f32 start_angle;
    f32 step_angle;
    u32 duration;
    u32 joints;
    Vec3 drift;
    f32 radius;
    RIBBON_Linear2DSettings *settings;
    u8 around_up;
    u8 unk_2D[3];
} FistStreakChop;

typedef struct {
    s32 lifetime;
    u32 unk_04;
} FistStreakConfig;

typedef struct {
    char *internal_name;
    s32 type;
    f32 reach;
    f32 transformed_reach;
    void *levels[8];
    void *mods[3];
    u8 level_ranks[32];
    u32 level;
    u32 ammo;
    u32 experience;
    u8 unk_68[8];
    s32 ownership;
} Gadget;

/* A panel found by its model, and the size of the stack of bots that may hit it. */
typedef struct {
    u32 model;
    s32 min_bots;
    s32 max_bots;
} GadgetBotPanelKind;

typedef struct {
    GadgetBotPanelKind kinds[3];
    u32 unk_24;
} GadgetBotPanelKinds;

typedef struct {
    u32 object_group;
    u32 object_id;
    f32 unk_08;
    u32 unk_0C;
    s32 name;
    s32 description;
    s32 name_prefix;
    s32 name_suffix;
    u32 unk_20[3];
    u32 icon;
    u32 price;
    u32 experience_needed;
    s32 unk_38;
    u32 ammo_price;
    u32 ammo_max;
    u32 ammo_pickup;
    u32 ammo_type;
    u32 menu_object_group;
    u32 menu_object_id;
    u32 unk_54;
} GadgetLevel;

typedef struct {
    u32 object_group;
    u32 object_id;
    u32 unk_08;
    u32 unk_0C;
    s32 name;
    s32 description;
    s32 name_prefix;
    u32 icon;
    u32 color;
    u32 price;
} GadgetMod;

typedef struct {
    u32 gadget;
    FLASH_EmitterConfig flash;
    u32 texture;
} GadgetTargetData;

typedef struct {
    Vec3 offset;
    f32 unk_0C;
    f32 gravity;
    f32 speed;
    f32 min_normal_y;
    f32 max_forward;
    f32 max_up;
    u8 any_surface;
    u8 allow_flagged_surface;
    u8 unk_26[2];
} GloveConfig;

typedef struct {
    u8 hologram;
    u8 unk_01[3];
    f32 chance;
} HologramChance;

typedef struct {
    HologramChance *entries;
    u32 count;
} HologramChances;

typedef struct {
    void *is_targetable;
    void *goop;
    void *get_collision_point;
} InkTargetCallbacks;

typedef struct {
    u32 color;
    s32 name;
} KeycardKind;

/* A point of a skinned model and the two bones that carry it. */
typedef struct {
    Vec3 position;
    u32 first_bone;
    f32 first_weight;
    u32 second_bone;
    f32 second_weight;
} MOBY_SkinnedModelTag;

typedef struct {
    u32 hash;
    char *name;
} MonocleEnemyPicture;

typedef struct {
    MonocleEnemyPicture variants[4];
} MonocleEnemyPictures;

/* How an object follows the object below it. */
typedef struct {
    f32 range;
    u32 interval;
    u32 mask;
    u32 value;
    u8 destroy_with_mover;
    u8 rigid_only;
    u8 search;
    u8 unk_13[5];
} MoverMobyConfig;

typedef struct {
    s32 frames_min;
    s32 frames_max;
    f32 first_size_min;
    f32 first_size_max;
    u32 first_color_from;
    u32 first_color_to;
    f32 second_size_min;
    f32 second_size_max;
    u32 second_color_from;
    u32 second_color_to;
    s32 unk_28;
    u8 unk_2C[4];
} MuzzleFlashParams;

/* How far and in which cone a weapon finds a target by itself. */
typedef struct {
    f32 width;
    f32 min_cosine;
    f32 cone_slope;
    f32 min_cosine_aimed;
    f32 back_off;
    u8 always;
    u8 prefer_lower;
    u8 need_sight;
    u8 preferred_only;
    u8 use_cone;
    u8 ally_targets;
    u8 unk_1A[2];
} PLAYER_AutoAimConfig;

/* How far and in which cone a weapon finds a target by itself. */
typedef struct {
    PLAYER_AutoAimConfig config;
    u8 unk_1C[4];
} PLAYER_AutoAimConfigSlot;

/* The barrels of one form of the weapon. */
typedef struct {
    Vec3 position[7];
} RynoShotPattern;

typedef struct {
    u32 form;
    LWSHRAPNEL_Config *config;
    u8 smoke;
    u8 unk_09[3];
} ShrapnelKind;

typedef struct {
    u8 unk_00;
    u8 unk_01[3];
    u32 tie_count;
    u8 unk_08;
    u8 unk_09[3];
} ThrowTieLevel;

typedef struct {
    f32 scale;
    f32 radius[7];
    f32 dust_size;
    f32 speed;
} TornadoConfig;

typedef struct {
    f32 damage;
    f32 unk_04;
    f32 duration;
    f32 unk_0C;
    f32 speed;
    SpringParams turn;
    f32 dust_rate;
    f32 dust_angle;
    DUST_Config *dust;
    f32 smoke_rate;
    f32 smoke_angle;
    SmokeConfig *smoke;
    f32 trail_offset;
    u8 unk_3C[4];
} TrackingRocketParams;

typedef struct {
    u32 gadget;
    f32 height;
    f32 radius;
    u32 model;
    s32 help;
    char *help_name;
    u8 help_flag;
    u8 unk_19[3];
} WeaponPickupInfo;

typedef struct {
    WeaponPickupInfo entries[19];
    u8 unk_214[4];
} WeaponPickupTable;

typedef struct {
    f32 start_width;
    f32 end_width;
    f32 texture_step;
    f32 scroll_speed;
} WhipLineConfig;

/* How the thrown wrench turns. */
typedef struct {
    f32 phase_step;
    f32 spin_step;
    void *report;
    u32 unk_0C;
} WrenchSharedParams;

/* The look of the streak behind a wrench; textures and materials are indices. */
typedef struct {
    s16 texture;
    s16 tint_texture;
    s16 material;
    s16 tint_material;
    s16 alpha;
    u16 tint_alpha;
    u16 color;
    u16 tint_color;
} WrenchStreakLook;

/* The way of a wrench through one swing; its points come in pairs. */
typedef struct {
    WrenchStreakVertex *points;
    u32 point_count;
    u8 *pair_at_frame;
    u32 frame_count;
    u32 max_pairs;
    u32 start_frame;
    u32 fade_frames;
    u32 min_tail_frames;
    u32 max_tail_frames;
} WrenchStreakPath;

typedef struct {
    Vec3 position;
    u8 normal[3];
    u8 unk_0F;
} WrenchStreakVertex;
