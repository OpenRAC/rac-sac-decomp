/* Settings of the states of the arena enemies. */

typedef struct {
    s32 anim;
    f32 speed;
    f32 blend;
} AnimData;

typedef struct {
    AnimData data;
    u8 unk_0C[4];
} AnimDataSlot;

typedef struct {
    AnimData *wait_anim;
    AnimData *walk_anim;
    AnimData *jump_anim;
    AnimData *land_anim;
    NavigateParams *nav_params;
    NavSpring *nav_spring;
} ArenaEnterConfig;

typedef struct {
    AnimData *aim_anim;
    AnimData *charge_anim;
    u8 timed_charge;
    AnimData *fire_anim;
    AnimData *recover_anim;
    u8 shot_count;
    f32 *shot_times;
    AnimData *start_anim;
    NavigateParams *nav_params;
    s32 bone;
    Vec3 offset;
    f32 unk_34;
} ArenaFireProjectileConfig;

typedef struct {
    AnimData *anim;
    f32 hit_interval;
    f32 knockback_radius;
    void *restrict_movement;
    f32 duration;
} ArenaGetHitConfig;

typedef struct {
    ArenaGetHitConfig config;
    u8 unk_14[4];
} ArenaGetHitConfigSlot;

typedef struct {
    AnimData *anim;
    f32 start_time;
    f32 end_time;
    s32 unk_0C;
    f32 break_height;
    f32 hit_radius;
    f32 offset_forward;
    f32 offset_up;
    f32 offset_right;
    s32 bone;
    f32 unk_28;
    f32 range;
    f32 min_facing;
    f32 skips;
    u32 attack_id;
} ArenaMeleeConfig;

typedef struct {
    ArenaMeleeConfig config;
    u8 unk_3C[4];
} ArenaMeleeConfigSlot;

typedef struct {
    f32 follow_distance_squared;
    s32 damage_delay;
    NavSpring *nav_spring;
    NavigateParams *nav_params;
    AnimData *anim;
    AnimData *wait_anim;
    void *wait;
    f32 wait_radius;
} ArenaPathFollowConfig;

typedef struct {
    AnimData *anim;
    f32 duration;
    u8 random_start;
    u8 timed;
    u8 face_target;
    AnimData *turn_anim;
    f32 min_facing;
    NavigateParams *turn_params;
} ArenaPlayAnimConfig;

typedef struct {
    AnimData *animation;
    f32 start_range;
    f32 keep_range;
    u32 break_radius;
    NavigateParams *navigate;
    NavSpring *spring;
} ArenaPursueConfig;

typedef struct {
    AnimData *wind_up_anim;
    AnimData *rush_anim;
    AnimData *hit_anim;
    AnimData *recover_anim;
    AnimData *turn_anim;
    f32 reach;
    f32 hit_radius;
    f32 hit_height;
    u32 attack_id;
    NavigateParams *nav_params;
    NavSpring *nav_spring;
} ArenaRushAttackConfig;

typedef struct {
    ArenaRushAttackConfig config;
    u8 unk_2C[4];
} ArenaRushAttackConfigSlot;

typedef struct {
    f32 min_distance;
    f32 max_distance;
    f32 unk_08;
    f32 delay;
    f32 min_facing;
    f32 unk_14;
    u8 unk_18[2];
    u8 turn_first;
    u8 unk_1B[5];
} ArenaRushAttackParams;

typedef struct {
    u32 anim;
    f32 start_time;
    f32 end_time;
    u8 unk_0C[4];
} ArenaStunConfig;

typedef struct {
    AnimData *start_anim;
    AnimData *wind_up_anim;
    u8 timed_wind_up;
    f32 wind_up_time;
    AnimData *attack_anim;
    AnimData *end_anim;
    f32 hit_start;
    f32 hit_end;
    f32 delay;
    f32 reach;
    f32 radius;
    f32 height;
    f32 unk_30;
    f32 max_distance;
    f32 min_facing;
    u32 attack_id;
} ArenaWindUpMeleeConfig;

typedef struct {
    ArenaFireProjectileConfig *fire;
    f32 max_angle;
    f32 start_acceleration;
    f32 end_acceleration;
} SpiderBot_FireLaserShotConfig;
