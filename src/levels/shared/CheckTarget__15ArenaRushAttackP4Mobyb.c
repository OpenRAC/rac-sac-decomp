/* CheckTarget__15ArenaRushAttackP4Mobyb -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the rush reaches the target. Without a hit radius the distance
 * between both is compared, else the point in front of the enemy; with the flag
 * set the height counts too and a hit damages the target.
 *
 * The w component of the point in front of the enemy is stored but never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate Navigate;
typedef struct AnimData AnimData;

typedef struct SpringParams {
    float unk_00;
    float unk_04;
    float unk_08;
} SpringParams;

typedef struct SlowMotion {
    char pad_00[0x14];
} SlowMotion;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring;        /* 0x0C */
} NavigateParams;

typedef struct EnemyData {
    char pad_00[0x20];
    unsigned int statsId;           /* 0x20 */
    char pad_24[0x10];
} EnemyData;

typedef struct MobyType {
    int unk_00;
    EnemyData *forms;               /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct RushData {
    VEC4 target;                    /* 0x00 */
    float fallSpeed;                /* 0x10 */
    int moving;                     /* 0x14 */
    float turnSpeed;                /* 0x18 */
    float turnAngle;                /* 0x1C */
    float bestDistance;             /* 0x20 */
    unsigned char phase;            /* 0x24 */
    unsigned char facing;           /* 0x25 */
    unsigned char unk_26;
} RushData;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    RushData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
} ArenaStateMachine;

typedef struct ArenaRushAttackConfig {
    const AnimData *windUpAnim;     /* 0x00 */
    const AnimData *rushAnim;       /* 0x04 */
    char pad_08[0x8];
    const AnimData *turnAnim;       /* 0x10 */
    float reach;                    /* 0x14, squared when there is no hit radius */
    float hitRadius;                /* 0x18 */
    float hitHeight;                /* 0x1C */
    unsigned int attackId;          /* 0x20 */
    const NavigateParams *navParams;/* 0x24 */
} ArenaRushAttackConfig;

typedef struct ArenaRushAttackParams {
    float minDistance;              /* 0x00 */
    float maxDistance;              /* 0x04 */
    char pad_08[0x4];
    float delay;                    /* 0x0C */
    float facingDot;                /* 0x10 */
    char pad_14[0x4];
    unsigned char unk_18;
    char pad_19[0x1];
    unsigned char turnFirst;        /* 0x1A */
} ArenaRushAttackParams;

typedef struct ArenaRushAttack {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[0x4];
    unsigned char unk_0C;
    const ArenaRushAttackConfig *config;    /* 0x10 */
    const ArenaRushAttackParams *params;    /* 0x14 */
    Navigate *navigate;             /* 0x18 */
    float remaining;                /* 0x1C */
    void *nextState;                /* 0x20 */
} ArenaRushAttack;

extern unsigned int G_levelId;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

static __inline__ int IsZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

static __inline__ unsigned int GetStatsId(const Moby *moby)
{
    return moby->type->forms[moby->form].statsId;
}

static __inline__ float GetDamage(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetDamageType(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetDamageStrength(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ void AddScaledXZ(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ int IsWithin(const VEC3 *v, float radius)
{
    return v->x * v->x + v->y * v->y + v->z * v->z <= radius * radius;
}

static __inline__ int IsWithinXZ(const VEC3 *v, float radius)
{
    return v->x * v->x + v->z * v->z <= radius * radius;
}

int CheckTarget__15ArenaRushAttackP4Mobyb(ArenaRushAttack *self, Moby *moby, int damage)
{
    VEC3 target;
    VEC4 point;
    VEC3 delta;
    int hit;
    unsigned char noRadius;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    noRadius = IsZero(self->config->hitRadius);
    if (noRadius)
        return ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(0, (VEC3 *)&moby->pos) <= self->config->reach;

    AddScaledXZ(&point, &moby->pos, &moby->forward, self->config->reach);
    point.y = moby->pos.y + self->config->hitHeight;
    point.w = 1.0f;
    Subtract(&delta, &point, &target);
    if (damage) {
        hit = IsWithin(&delta, self->config->hitRadius);
        if (hit) {
            float amount = GetDamage(GetStatsId(moby), self->config->attackId);
            int type = GetDamageType(GetStatsId(moby), self->config->attackId);
            int strength = GetDamageStrength(GetStatsId(moby), self->config->attackId);

            ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, amount, type, strength, &moby->pos, &moby->forward, moby);
        }
    } else {
        hit = IsWithinXZ(&delta, self->config->hitRadius);
    }
    return hit;
}
