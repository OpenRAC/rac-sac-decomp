/* ExplosiveBee_Update__FP4Mobyf -- 5956 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one bee of a bee mine: it wanders around its swarm, fetches pickups, stings
 * a small target or explodes on an enemy, then comes back, dies or fades away.
 * As in the retail code, damage modes 0 and 1 and any unknown mode take the plain value,
 * and the target's hit handler is tested a second time just before the hit is sent.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    int unk_00;
    int unk_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef int (*HitFn)(float damage, Moby *target, int a, int b, void *pos, void *dir, Moby *source);

typedef struct MobyClass {
    char pad_00[0x10];
    int (*activate)(Moby *moby, float a, int b, int c, int d, int e, Moby *source); /* 0x10 */
    char pad_14[0x28];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *class;               /* 0x10 */
    char pad_14[0xC];
    HitFn hit;                      /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
} MobyType;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[0xC];
    unsigned int color;             /* 0x68 */
    char pad_6C[0x4];
    float timer;                    /* 0x70 */
};

/* A character object with virtual methods. */
typedef struct VirtualEntry {
    short delta;
    short index;
    void (*method)(void *self, Moby *moby);
} VirtualEntry;

typedef struct Character {
    int unk_00;
    VirtualEntry *methods;          /* 0x04 */
} Character;

typedef struct PLAYER {
    char pad_000[0xAC];
    VEC3 moveDirection;             /* 0x0AC */
    char pad_0B8[0xB0];
    float speed;                    /* 0x168 */
} PLAYER;

typedef struct TargetEntity {
    int kind;                       /* 0x00: -1 none, 0 a moby, 1 a bolt */
    union {
        Moby *moby;
        unsigned int bolt;
    } u;                            /* 0x04 */
    VEC3 point;                     /* 0x08 */
} TargetEntity;

typedef struct BeeState {
    VEC3 point;                     /* 0x00 */
    char pad_0C[0xC];
    TargetEntity target;            /* 0x18 */
    VEC3 stinger;                   /* 0x2C */
    unsigned int index;             /* 0x38 */
    Moby *swarm;                    /* 0x3C */
    char pad_40[0x8];
    float alpha;                    /* 0x48 */
    float speed;                    /* 0x4C */
    float hoverTime;                /* 0x50 */
    char pad_54[0x4];
    unsigned int level;             /* 0x58 */
    float scale;                    /* 0x5C */
    unsigned int attacks;           /* 0x60 */
    char pad_64[0x4C];
    int type;                       /* 0xB0 */
    unsigned char drawTail;         /* 0xB4 */
    unsigned char poisonous;        /* 0xB5 */
    char pad_B6[0x2];
    float blend;                    /* 0xB8 */
} BeeState;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int a;                          /* 0x08 */
    int b;                          /* 0x0C */
} DamageInfo;

typedef struct MobyPoisonConfig {
    int frames;                     /* 0x00 */
    float damage;                   /* 0x04 */
    int flags;                      /* 0x08 */
    int gadget;                     /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} MobyPoisonConfig;

/* A truth value returned as a one-byte object. */
typedef struct Flag {
    unsigned char value;
} Flag;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern DamageInfo g_weaponstats_damageInfo[];
extern SOUND_ASSET_HANDLE g_beemine_soundHandles[];
extern SOUND_ASSET_HANDLE D_L03_003D8828;
extern SOUND_ASSET_HANDLE D_L03_003D8830;
extern SOUND_ASSET_HANDLE D_L03_003D8838;
extern SOUND_ASSET_HANDLE D_L03_003D8840;
extern SOUND_ASSET_HANDLE D_L03_003D8848;
extern SOUND_ASSET_HANDLE D_L03_003D8850;
extern const float D_L03_002D6F00[];
extern const float D_L03_002D6F20[];
extern const char D_L03_002D17D8[];

extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);
extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance, unsigned char b, int c);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void PowerupAmmo_InitGoToPlayer__FP4MobyP6PLAYER(Moby *moby, PLAYER *player);
extern void PowerupHealth_InitGoToPlayer__FP4MobyP6PLAYER(Moby *moby, PLAYER *player);
extern void BOLTACTOR_MagnetByHandle__FUi(unsigned int handle);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const void *pos);
extern void KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(unsigned int id, const void *pos);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int result);
extern void MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(Moby *moby, const MobyPoisonConfig *config);
extern int SwarmManager_IsPoisonous__FP4Moby(Moby *swarm);
extern void SwarmManager_ReportDeath__FP4MobyUi(Moby *swarm, unsigned int index);
extern float ExplosiveBee_FlyToPoint__FP4MobyPC4VEC3f(Moby *self, const VEC3 *point, float height);
extern float ExplosiveBee_SlideToPoint__FP4MobyPC4VEC3(Moby *self, const VEC3 *point);
extern void ExplosiveBee_SetNextRandSwarmPos__FP4Moby(Moby *self);
extern void ExplosiveBee_AutoUpdateStingerColor__FP4Moby(Moby *self);
extern void ExplosiveBee_ConsiderTarget__FP4Moby(Moby *self);
extern int ExplosiveBee_VerifyTarget__FP4Moby(Moby *self);
extern void ExplosiveBee_ClearTarget__FP4Moby(Moby *self);
extern void ExplosiveBee_ScaleBee__FP4Mobyf(Moby *self, float scale);
extern void ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *center, float radius);
extern void ExplosiveBee_DrawTailEffects__FP4Moby(Moby *self);

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(Moby *self, const VEC3 *forward, const VEC3 *up)
{
    Cross((VEC3 *)&self->right, up, forward);
    self->right.w = 0.0f;
    Normalize((VEC3 *)&self->right);
    Cross((VEC3 *)&self->up, (VEC3 *)&self->forward, (VEC3 *)&self->right);
    self->up.w = 0.0f;
}

/* Turns the bee towards a point, keeping it upright. */
static __inline__ void LookAt(Moby *self, const VEC3 *point)
{
    Subtract((VEC3 *)&self->forward, point, (VEC3 *)&self->pos);
    Normalize((VEC3 *)&self->forward);
    BuildBasis(self, (VEC3 *)&self->forward, &G_UpVector);
}

static __inline__ void GetTargetPos(const TargetEntity *target, VEC3 *out)
{
    switch (target->kind) {
    case 0:
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(target->u.moby, out, 0, 1);
        break;
    case 1:
        *out = target->point;
        break;
    }
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.65661287e-10f;
}

static __inline__ int RandomInt(int n)
{
    return rand() % n;
}

static __inline__ const DamageInfo *GetDamageInfo(int index)
{
    return &g_weaponstats_damageInfo[index];
}

static __inline__ void PlayStingSound(Moby *self, int index)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &g_beemine_soundHandles[index], 1.0f, 1.0f, 1, 1.0f, 0, 0);
}

static __inline__ int IsType(const BeeState *state, int type)
{
    return state->type == type;
}

static __inline__ int IsResult(int result, int expected)
{
    return result == expected;
}

/* Whether an idle bee stops for a moment where it is. */
static __inline__ int ShouldHover(const BeeState *state)
{
    return !IsType(state, 2) && !IsType(state, 3) && !IsType(state, 5) && RandomUnit() < 0.05f;
}

/* Whether the bee survives its attack and flies again. */
static __inline__ Flag ShouldAttackAgain(const BeeState *state, int result)
{
    Flag again;

    again.value = 0;
    if (state->attacks < 4 && (state->type == 0 || state->type == 2 || state->type == 5)) {
        int maxAttacks = 3;

        if (!IsResult(result, 3) && state->level >= 3 && (int)(maxAttacks - state->attacks) > RandomInt(3)) {
            again.value = 1;
        }
    }
    return again;
}

static __inline__ Character *GetCharacter(const Moby *moby)
{
    if (moby->type->class->flags & 0x8000) {
        return moby->state;
    }
    return 0;
}

/* Tells the character of a moby, if it has one, that it was stung. */
static __inline__ void NotifyCharacter(Moby *moby)
{
    Character *character = GetCharacter(moby);

    if (character != 0) {
        VirtualEntry *entry = &character->methods[2];

        entry->method((char *)character + entry->delta, moby);
    }
}

/* Sends the pickup the bee has reached to the player. */
static __inline__ void CollectPickup(Moby *self, BeeState *state, PLAYER *player)
{
    switch (state->target.u.moby->type->id) {
    case 0x23823240:
        PowerupAmmo_InitGoToPlayer__FP4MobyP6PLAYER(state->target.u.moby, player);
        break;
    case 0x804865E2:
        PowerupHealth_InitGoToPlayer__FP4MobyP6PLAYER(state->target.u.moby, player);
        break;
    case 0x0B3B7040:
    case 0x189A6DE7:
    case 0x78F48A6C:
    case 0x4A5B389E:
        state->target.u.moby->type->class->activate(state->target.u.moby, 0.0f, 1, 0, 0, 0, self);
        break;
    }
}

static __inline__ int DispatchHit(Moby *target, int index, void *pos, void *dir, Moby *self)
{
    MobyType *type;
    DamageInfo *info;
    float damage;

    type = target->type;
    if (type->hit == 0)
        return -1;
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 0:
    case 1:
        damage = info->value;
        break;
    case 2:
        damage = info->value * 0.5f;
        break;
    default:
        damage = info->value;
        break;
    }
    return type->hit(damage, target, info->a, info->b, pos, dir, self);
}

void ExplosiveBee_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    BeeState *state = self->state;
    PLAYER *player;
    VEC4 targetPos;
    VEC4 work;
    VEC3 offset;

    if (state->scale < D_L03_002D6F20[state->level]) {
        state->scale += 0.05f;
    }
    self->timer += 1.0f;
    player = g_pActivePlayer;
    PROFILER_BeginBlock__FPCcUi(D_L03_002D17D8, 1);

    switch (self->mode) {
    case 0:
        if (ExplosiveBee_FlyToPoint__FP4MobyPC4VEC3f(self, &state->point, 0.3f) < state->speed + D_L03_002D6F00[state->level]) {
            self->mode = 1;
        }
        /* fall through */

    case 1:
        ExplosiveBee_SetNextRandSwarmPos__FP4Moby(self);
        ExplosiveBee_AutoUpdateStingerColor__FP4Moby(self);
        state->drawTail = 1;
        state->speed = 0.1f;
        self->mode = 2;
        break;

    case 2:
        ExplosiveBee_ConsiderTarget__FP4Moby(self);
        if (ExplosiveBee_FlyToPoint__FP4MobyPC4VEC3f(self, &state->point, 0.0f) < state->speed + D_L03_002D6F00[state->level]) {
            unsigned char hover = ShouldHover(state);

            if (hover) {
                self->mode = 3;
            } else {
                ExplosiveBee_SetNextRandSwarmPos__FP4Moby(self);
            }
        } else if (state->type == 3 || state->type == 5) {
            AddScaled(&state->point, &player->moveDirection, player->speed * 15.0f);
            AddScaled((VEC3 *)&self->pos, &player->moveDirection, player->speed * 15.0f);
        }
        break;

    case 3:
        ExplosiveBee_AutoUpdateStingerColor__FP4Moby(self);
        state->drawTail = 1;
        state->speed = 0.1f;
        self->mode = 4;
        break;

    case 4:
        ExplosiveBee_ConsiderTarget__FP4Moby(self);
        state->hoverTime += 1.0f;
        if (state->hoverTime > 100.0f || RandomUnit() < 0.05f) {
            state->hoverTime = 0.0f;
            self->mode = 1;
        } else {
            self->pos.y += sinf(state->hoverTime * 25.0f * 3.14159274f / 180.0f) * 0.03f;
        }
        break;

    case 5:
        ExplosiveBee_AutoUpdateStingerColor__FP4Moby(self);
        state->drawTail = 1;
        state->speed = 0.2f;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D8828, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        self->mode = 6;
        break;

    case 6:
        if (!ExplosiveBee_VerifyTarget__FP4Moby(self)) {
            self->mode = 1;
            ExplosiveBee_ClearTarget__FP4Moby(self);
            break;
        }
        GetTargetPos(&state->target, &state->point);
        if (ExplosiveBee_FlyToPoint__FP4MobyPC4VEC3f(self, &state->point, 0.0f) < state->speed + 0.4f) {
            switch (state->target.kind) {
            case -1:
                break;
            case 0:
                CollectPickup(self, state, player);
                break;
            case 1:
                BOLTACTOR_MagnetByHandle__FUi(state->target.u.bolt);
                break;
            }
            self->mode = 1;
            ExplosiveBee_ClearTarget__FP4Moby(self);
            ExplosiveBee_SetNextRandSwarmPos__FP4Moby(self);
        }
        break;

    case 7:
        ExplosiveBee_AutoUpdateStingerColor__FP4Moby(self);
        state->drawTail = 1;
        state->speed = 0.2f;
        GetTargetPos(&state->target, (VEC3 *)&targetPos);
        LookAt(self, (VEC3 *)&targetPos);
        ExplosiveBee_ScaleBee__FP4Mobyf(self, state->scale);
        self->mode = 8;
        break;

    case 8:
        if (!ExplosiveBee_VerifyTarget__FP4Moby(self)) {
            self->mode = 1;
            ExplosiveBee_ClearTarget__FP4Moby(self);
            break;
        }
        GetTargetPos(&state->target, &state->point);
        state->blend += 0.23f;
        Lerp((VEC3 *)&self->pos, (VEC3 *)&self->pos, &state->point, state->blend);
        if (state->blend >= 1.0f) {
            NotifyCharacter(state->target.u.moby);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(2, &self->pos);
            state->blend = 0.0f;
            if (state->attacks < 5) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D8830, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                self->mode = 1;
                ExplosiveBee_ClearTarget__FP4Moby(self);
                state->attacks++;
            } else {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D8850, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                state->drawTail = 0;
                SwarmManager_ReportDeath__FP4MobyUi(state->swarm, state->index);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
        }
        break;

    case 9:
        if (!ExplosiveBee_VerifyTarget__FP4Moby(self)) {
            self->mode = 1;
            ExplosiveBee_ClearTarget__FP4Moby(self);
            break;
        }
        Copy4(&work, &self->pos);
        work.y += 0.25f;
        Subtract(&offset, (VEC3 *)&work, (VEC3 *)&state->target.u.moby->pos);
        SetLength(&offset, 2.0f);
        Add(&state->point, &offset, (VEC3 *)&self->pos);
        LookAt(self, (VEC3 *)&state->target.u.moby->pos);
        ExplosiveBee_ScaleBee__FP4Mobyf(self, state->scale);
        ExplosiveBee_AutoUpdateStingerColor__FP4Moby(self);
        state->drawTail = 1;
        state->speed = 0.5f;
        if (SwarmManager_IsPoisonous__FP4Moby(state->swarm)) {
            state->poisonous = 1;
        }
        self->mode = 10;
        /* fall through */

    case 10: {
        float distance;

        if (!ExplosiveBee_VerifyTarget__FP4Moby(self)) {
            self->mode = 1;
            ExplosiveBee_ClearTarget__FP4Moby(self);
            break;
        }
        if (state->target.u.moby == 0) {
            break;
        }
        state->speed -= 0.01f;
        distance = ExplosiveBee_SlideToPoint__FP4MobyPC4VEC3(self, &state->point);
        if (distance < state->speed + D_L03_002D6F00[state->level] || state->speed <= 0.0f) {
            GetTargetPos(&state->target, (VEC3 *)&targetPos);
            LookAt(self, (VEC3 *)&targetPos);
            ExplosiveBee_ScaleBee__FP4Mobyf(self, state->scale);
            if (state->type == 2) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D8838, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            } else {
                PlayStingSound(self, state->level >= 3 ? 3 : 2);
            }
            self->mode = 11;
        }
        break;
    }

    case 11:
        if (!ExplosiveBee_VerifyTarget__FP4Moby(self)) {
            self->mode = 1;
            ExplosiveBee_ClearTarget__FP4Moby(self);
            break;
        }
        GetTargetPos(&state->target, &state->point);
        if (ExplosiveBee_FlyToPoint__FP4MobyPC4VEC3f(self, &state->point, 0.7f) < state->speed + D_L03_002D6F00[state->level]) {
            self->mode = 13;
            state->drawTail = 0;
        } else {
            state->drawTail = 1;
        }
        break;

    case 13: {
        int result = 3;

        if (state->target.kind == 0 && state->target.u.moby->type->hit != 0) {
            int index;

            GetTargetPos(&state->target, (VEC3 *)&targetPos);
            targetPos.w = 1.0f;
            Subtract((VEC3 *)&work, (VEC3 *)&targetPos, &state->stinger);
            Normalize((VEC3 *)&work);
            index = state->type == 2 ? 0x39 : 0x31;
            result = DispatchHit(state->target.u.moby, index + state->level, &targetPos, &work, self);
            GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, 4, state->target.u.moby, result);
            if (state->poisonous) {
                MobyPoisonConfig config;
                const DamageInfo *info = GetDamageInfo(state->level + 0x41);

                config.frames = 75;
                config.player = player;
                config.damage = info->value;
                config.flags = info->b;
                config.gadget = 4;
                MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(state->target.u.moby, &config);
            }
        }
        state->poisonous = 0;
        if (state->type == 2) {
            KABOOM_Emit__F22KABOOM_SortedBuiltinIDPC4VEC3(11, &self->pos);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D8840, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        } else {
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(1, &self->pos);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D8848, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        if (ShouldAttackAgain(state, result).value) {
            ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f(&state->point, (VEC3 *)&self->pos, 3.5f);
            state->point.y = self->pos.y + 2.5f;
            self->mode = 12;
            state->speed = 0.1f;
            state->drawTail = 1;
            state->attacks++;
        } else {
            SwarmManager_ReportDeath__FP4MobyUi(state->swarm, state->index);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        break;
    }

    case 12:
        if (!ExplosiveBee_VerifyTarget__FP4Moby(self)) {
            self->mode = 1;
            ExplosiveBee_ClearTarget__FP4Moby(self);
            break;
        }
        if (ExplosiveBee_FlyToPoint__FP4MobyPC4VEC3f(self, &state->point, 0.0f) < state->speed + D_L03_002D6F00[state->level]) {
            self->mode = 10;
        } else {
            state->drawTail = 1;
        }
        break;

    case 14:
        state->swarm = 0;
        state->drawTail = 0;
        ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f(&state->point, &state->point, state->type == 2 ? 1.5f : 0.5f);
        self->mode = 15;
        break;

    case 15:
        if (ExplosiveBee_FlyToPoint__FP4MobyPC4VEC3f(self, &state->point, 0.0f) < state->speed + D_L03_002D6F00[state->level]) {
            ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f(&state->point, &state->point, state->type == 2 ? 1.5f : 0.5f);
        }
        if (state->alpha != 0.0f) {
            state->alpha -= 510.0f * (1.0f / 25.0f);
            if (state->alpha < 0.0f) {
                state->alpha = 0.0f;
            }
            self->color = ((unsigned int)state->alpha << 24) | (self->color & 0xFFFFFF);
        } else {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        break;
    }
    PROFILER_EndBlock__FPCc(D_L03_002D17D8);
    ExplosiveBee_DrawTailEffects__FP4Moby(self);
}
