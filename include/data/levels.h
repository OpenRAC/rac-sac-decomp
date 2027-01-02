/* Missions, challenges, objects and settings of the levels. */

typedef struct {
    s32 type;
    u32 bolts;
    u32 item;
    u32 mod;
} ArenaReward;

typedef struct {
    s32 picture;
    s32 required[3];
    ArenaReward reward;
    u32 experience[2];
    u32 bolts;
    s32 unk_2C;
} ArenaChallenge;

/* A kind of arena enemy and its share of the experience. */
typedef struct {
    u32 type;
    u32 form;
    s32 experience;
} ArenaEnemyKind;

typedef struct {
    ArenaEnemyKind kinds[19];
    u8 unk_E4[4];
} ArenaEnemyKinds;

typedef struct {
    s32 group_title;
    s32 first_title;
    s32 first_description;
    s32 unk_0C;
    u32 win_count_flag;
    u32 won_flag;
    u8 first_won_bit;
    u8 unk_19[3];
    u8 all_won_bit;
    u8 unk_1D[3];
} ArenaLevel;

/* Level, challenge and time of the arena. */
typedef struct {
    void *challenges[8];
    void *level;
    s32 level_to_load;
    s32 active_challenge;
    s32 last_challenge;
    s32 challenge_count;
    f32 timer;
    u8 in_challenge;
    u8 quit;
    u8 unk_3A[2];
    s32 enter_movie;
    s32 exit_movie;
    u8 unk_44[4];
} ArenaState;

typedef struct {
    Vec2 speed;
    Vec2 scale;
    u32 color;
    u8 texture;
    u8 sphere;
    u8 unk_16[2];
} BlastSpherePass;

/* A form of bolt: its model, worth, collision radius and glow cards. */
typedef struct {
    s32 model;
    s32 bolts;
    f32 radius;
    u32 unk_0C;
    u32 unk_10;
    u32 card_count;
    u32 color;
    f32 size;
    f32 size_step;
    f32 offset;
    f32 offset_step;
} BoltForm;

typedef struct {
    BoltForm forms[5];
    u8 unk_DC[4];
} BoltForms;

/* A corner of a textured triangle. */
typedef struct {
    u16 u;
    u16 v;
    u16 unk_04;
    s8 normal[3];
    u8 unk_09[3];
    Vec3 position;
} BoxCorner;

/* The form of a breakable object before its model is known. */
typedef struct {
    u8 unk_00[16];
    void *collision;
    void *geometry;
    u8 unk_18[32];
} BreakableForm;

/* Sound of a class of breakable scenery; the last entry is the default. */
typedef struct {
    u32 sound_class;
    u32 bank;
    u32 sound;
    s32 level;
} BreakableSound;

typedef struct {
    u16 draw_flags;
    u8 unk_02[2];
    u8 update_distance;
    u8 unk_05[3];
    u32 weapon;
} CactusPirateForm;

typedef struct {
    f32 blend_rate;
    f32 duration;
} CameraShot;

typedef struct {
    f32 speed;
    f32 from;
    f32 to;
} CameraSwing;

typedef struct {
    CameraSwing swings[5];
    u8 unk_3C[4];
} CameraSwingTable;

typedef struct {
    char *name;
    s32 type;
    s32 unk_08;
    f32 value;
} CfgAttr;

typedef struct {
    char *name;
    void *data;
    s32 count;
    s32 type;
    u8 written;
    u8 unk_11[3];
    CfgAttr *attributes;
    s32 attribute_count;
    f32 minimum;
    f32 maximum;
    u8 unk_24[4];
} CfgField;

typedef struct {
    char *name;
    CfgField *fields;
    s32 field_count;
    s32 type;
    CfgAttr *attributes;
    s32 attribute_count;
    u8 written;
    u8 unk_19[3];
    f32 minimum;
    f32 maximum;
    u8 unk_24[4];
} CfgGroup;

typedef struct {
    s32 title;
    s32 description;
} CodeText;

typedef struct {
    u32 start;
    u32 end;
} ColorPair;

/* Forms of the chunks that a kind of crate breaks into. */
typedef struct {
    s32 count;
    s32 forms[4];
} CrateChunkForms;

typedef struct {
    CrateChunkForms kinds[5];
    u8 unk_64[4];
} CrateChunkFormTable;

/* Settings shared by all crates of a kind. */
typedef struct {
    f32 cell_size;
    u8 dimmed;
    u8 unk_05[3];
} CrateShared_Config;

/* Motion of the stick-driven cursor. */
typedef struct {
    f32 acceleration;
    f32 deceleration;
    f32 maximum_speed;
    u8 unk_0C[4];
} CursorMotion;

typedef struct {
    u32 model;
    f32 distance;
} DoorTravel;

typedef struct {
    f32 strafe_step;
    s32 time_min;
    s32 time_max;
    f32 distance_min;
    f32 distance_max;
    u32 unk_14;
} FinalBossCircleStrafeConfig;

typedef struct {
    u32 upper_bone;
    u32 forward_anim;
    u32 backward_anim;
    f32 upper_frequency;
    f32 upper_damping;
} FinalBossMovementConfig;

typedef struct {
    FinalBossMovementConfig config;
    u32 unk_14;
} FinalBossMovementSlot;

typedef struct {
    s32 level;
    u32 played_flag;
    u32 unlocked_flag;
    u32 challenge_count;
    u32 rewards[5];
} GadgetBotSection;

typedef struct {
    GadgetBotSection sections[3];
    u8 unk_6C[4];
} GadgetBotSectionTable;

typedef struct {
    u32 model;
    Vec3 offset;
    s32 enter_animations[3];
    s32 exit_animations[3];
    s32 variant_count;
    u32 prop_models[2];
    u16 draw_flags;
    u8 unk_36[2];
    s32 prompt_text;
    f32 hide_time;
} HideObjectConfig;

typedef struct {
    f32 distance;
    f32 height;
    f32 azimuth;
    f32 look_up;
} KlunkCameraConfig;

/* Experience that a level gives in the first and in a later play. */
typedef struct {
    s32 first_play;
    s32 replay;
} LevelExperience;

typedef struct {
    void *missions;
    u32 count;
} LevelMissions;

typedef struct {
    void *trigger;
    u8 unk_04[4];
    u64 visibility;
} LevelRegion;

typedef struct {
    u32 type;
    u32 model;
    s32 turn;
    f32 scale;
    Vec3 offset;
} MaskPlacement;

typedef struct {
    MaskPlacement entries[55];
    u8 unk_604[4];
} MaskPlacementTable;

typedef struct {
    u32 condition;
    u32 id;
    u32 value;
} MissionCondition;

typedef struct {
    u16 x;
    u16 y;
    u32 icon;
    s32 unk_08;
    s32 sub_node;
} MissionMapIcon;

typedef struct {
    f32 height;
    f32 depth;
} ShieldPoint;

/* The key of a sound stream and its track. */
typedef struct {
    u32 key;
    u32 track;
} SignatureTrack;

typedef struct {
    Vec3 axis;
    f32 angle;
    f32 speed;
} StatueArmPose;

typedef struct {
    u8 type;
    u8 unk_01[3];
    u32 title;
    u32 description;
    s32 state;
    s32 order;
    MissionCondition opens;
    MissionCondition completes;
    void *map_icons;
    s32 level;
    u32 kind;
    s32 level_name;
    s32 unk_3C;
    u32 level_description;
    u32 planet;
    u32 picture;
    u32 unk_4C[5];
} tMISSION;

typedef struct {
    s32 level;
    u32 played_flag;
    u32 unlocked_flag;
    u32 rewards[3];
} VehicleChallengeSection;

typedef struct {
    VehicleChallengeSection sections[3];
    u8 unk_48[8];
} VehicleChallengeTable;
