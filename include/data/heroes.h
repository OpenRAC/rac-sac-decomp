/* Settings of the states of the heroes. */

/* Speeds and animation of a hero who moves on the ground. */
typedef struct {
    f32 start_speed;
    f32 end_speed;
    u32 animation;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    s32 transition;
} PLAYER_GROUND_MOVES;

typedef struct {
    PLAYER_GROUND_MOVES moves[3];
    u8 unk_54[4];
} ClankGroundMoves;

typedef struct {
    s32 first_animation;
    f32 start;
    f32 end;
    s32 second_animation;
    u8 alternate;
    u8 unk_11[7];
} ClankPunchAnimConfig;

/* Flames, dust and smoke of the hero's foot rockets. */
typedef struct {
    f32 flame_rate;
    f32 dust_rate;
    f32 smoke_rate;
    void *flame_config;
    void *dust_config;
    void *smoke_config;
    f32 smoke_speed;
    u8 alternate;
    u8 unk_1D[3];
} ClankRocketConfig;

/* The same as the rockets of his boots, for a kick. */
typedef struct {
    f32 flame_rate;
    f32 dust_rate;
    f32 smoke_rate;
    void *flame_config;
    void *dust_config;
    void *smoke_config;
    f32 smoke_speed;
    u8 alternate;
    u8 unk_1D[3];
} ClankRocketKickConfig;

typedef struct {
    s32 level;
    s32 experience;
    s32 hitpoints;
} HeroLevel;

typedef struct {
    HeroLevel levels[71];
    u8 unk_354[4];
} HeroLevelTable;

/* Animations and distances of a hero who hangs on a ledge. */
typedef struct {
    u32 grab_animation;
    u32 hang_animation;
    u32 left_animation;
    u32 right_animation;
    u32 climb_animation;
    u32 jump_animation;
    f32 unk_18;
    f32 jump_gravity;
    f32 jump_move_speed;
    f32 end_height;
    f32 hang_distance;
    f32 reach_height;
    f32 minimum_height;
    f32 end_depth;
    f32 side_height;
    f32 side_depth;
    f32 move_start_time;
    f32 move_end_time;
    f32 move_speed;
    f32 sphere_height;
    f32 sphere_radius;
    f32 sphere_back;
} LedgeGrabConfig;

/* What a player character does on an event, and which character it is. */
typedef struct {
    void *reset;
    void *post_init;
    void *update;
    void *unk_0C;
    void *update_targets;
    void *unk_14;
    void *damage;
    void *died;
    void *update_controls;
    void *unk_24;
    void *show;
    void *unk_2C;
    void *activate;
    void *deactivate;
    void *weapon_select;
    void *unk_3C;
    void *kill;
    s32 hero;
} PLR_VTABLE;

/* Range and filter of one rate that the motion predictor follows. */
typedef struct {
    f32 low;
    f32 high;
    f32 damping;
    f32 gain;
} PredictorConstraint;

/* The limits used to guess where a player is going. */
typedef struct {
    PredictorConstraint speed;
    PredictorConstraint acceleration;
    PredictorConstraint turn;
    PredictorConstraint turn_change;
} PredictorConstraints;

/* Cone in which a punch looks for a target. */
typedef struct {
    f32 height;
    f32 slope;
    f32 cosine;
    f32 distance;
} PunchTargetConfig;

/* Times, lunge, hit sphere, animation and noise of a punch. */
typedef struct {
    PunchTargetConfig target;
    f32 queue_start;
    f32 chain_start;
    f32 chain_end;
    u32 buttons;
    f32 lunge_start;
    f32 lunge_end;
    f32 lunge_speed;
    f32 ground_radius;
    f32 hit_start;
    f32 hit_end;
    f32 damage_scale;
    f32 radius;
    Vec3 offset;
    u8 has_offset;
    u8 unk_4D[3];
    u32 bone;
    s32 strength;
    u32 animation;
    f32 cancel_time;
    f32 start_time;
    f32 speed;
    u8 has_noise;
    u8 unk_69[3];
    AudioEventParams noise;
    u8 unk_84[4];
} PunchConfig;

typedef struct {
    f32 start;
    f32 end;
} StealthTakeDownButtonConfig;

/* Camera place of a stealth take-down. */
typedef struct {
    f32 distance;
    f32 height;
    f32 look_up;
} TakeDownCamera;

/* Buttons, cameras, animation and hit times of a stealth take-down. */
typedef struct {
    f32 button_start;
    f32 button_end;
    TakeDownCamera cameras[2];
    u32 animation;
    f32 animation_rate;
    f32 animation_speed;
    f32 hit_times[3];
    s32 faction;
} StealthTakeDownConfig;

/* Animation of a jump or fall by the side to which the hero moves. */
typedef struct {
    u32 forward;
    u32 left;
    u32 right;
    u32 back;
} StrafeAnimations;

typedef struct {
    StealthTakeDownConfig kinds[3];
    u8 unk_B4[4];
} TakeDownTable;

/* Animation of a hero who holds a pair of weapons. */
typedef struct {
    u32 blend;
    u32 animation;
    s32 weapon_mode;
    u32 bone;
    u32 second_bone;
    u8 unk_14[4];
} WeaponAkimboIdleConfig;

/* Animation that draws a pair of weapons. */
typedef struct {
    u32 blend;
    u32 animation;
    s32 weapon_mode;
    u32 next_animation;
    u32 bone;
    u32 second_bone;
} WeaponAkimboPullOutConfig;

/* Animation that catches a thrown weapon. */
typedef struct {
    u32 blend;
    u32 animation;
    u32 bone;
    f32 catch_time;
} WeaponCatchConfig;

/* Animation that fires a weapon. */
typedef struct {
    u32 blend;
    u32 animation;
    s32 weapon_mode;
    u32 next_animation;
    s32 weapon_state;
    u32 bone;
    u8 match_weapon;
    u8 unk_19[7];
} WeaponFireConfig;

/* Start and end animations of a weapon that fires a stream. */
typedef struct {
    u32 blend;
    u32 start_animation;
    u32 start_next_animation;
    u32 end_animation;
    u32 end_next_animation;
    s32 weapon_mode;
    s32 weapon_state;
    u32 bone;
} WeaponFireStreaming3PartConfig;

/* Animation that fires a weapon as long as its state lasts. */
typedef struct {
    u32 blend;
    u32 animation;
    s32 weapon_mode;
    s32 weapon_state;
    u32 bone;
    u8 unk_14[4];
} WeaponFireStreamingConfig;

/* Animation of a hero who holds a weapon. */
typedef struct {
    u32 blend;
    u32 animation;
    s32 weapon_mode;
    u32 bone;
} WeaponIdleConfig;

typedef struct {
    u32 gadget;
    s32 weapon_mode;
} WeaponNoAnimIfNoAmmoConfig;

/* Animation that draws a weapon. */
typedef struct {
    u32 blend;
    u32 animation;
    s32 weapon_mode;
    u32 next_animation;
    u32 bone;
    u8 unk_14[4];
} WeaponPullOutConfig;

/* A punch with the weapon in the hand. */
typedef struct {
    s32 weapon_mode;
    s32 weapon_state;
    u32 weapon_bone;
    u32 second_bone;
    s32 reset_weapon;
    void *punch;
} WeaponPunchConfig;
