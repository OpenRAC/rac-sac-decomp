/* Update__25ArenaAmoeboidSmall_Spewedf -- 1056 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the spewed blob along its up axis while its rise speed decays. When it hits
 * something it hurts a moby in the way, then either buds a new small amoeboid from
 * the parent or explodes.
 *
 * The height of the bud offset is computed and stored with the other two axes and then
 * replaced by a fixed one before it is read, as in the original code.
 */

#define MAX_BUDS 12

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby Moby;
typedef struct Navigate Navigate;

typedef void (*DamageFunc)(Moby *moby, float damage, int type, int strength, const VEC4 *pos,
    const VEC4 *dir, Moby *attacker);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFunc damage;              /* 0x20 */
} MobyType;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
};

typedef struct BudSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} BudSlot;

typedef struct AmoeboidState {
    BudSlot buds[MAX_BUDS];         /* 0x000 */
} AmoeboidState;

typedef struct SmallState {
    char pad_00[0x20];
    Moby *parent;                   /* 0x020 */
    char pad_24[0x25C];
    Moby *spawner;                  /* 0x280 */
} SmallState;

typedef struct SmallParams {
    char pad_00[0x34];
    float budChance;                /* 0x34 */
    float budWeight;                /* 0x38 */
} SmallParams;

typedef struct SpewedData {
    Moby *parent;                   /* 0x00 */
    float riseSpeed;                /* 0x04 */
} SpewedData;

typedef struct StateMachine {
    char pad_00[0xC];
    SpewedData *data;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaAmoeboidSmall_Spewed {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ArenaAmoeboidSmall_Spewed;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern int G_levelId;
extern int rand(void);
extern void *memset(void *dst, int value, unsigned int size);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit,
    CollSurfaceInfo *info, const VEC4 *from, const VEC4 *dir, float length, int a, int b,
    const Moby *ignore, unsigned int c, unsigned int d);
extern int MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(float *hit,
    VEC3 *normal, CollSurfaceInfo *info, const VEC4 *center, float radius, int a, int b, Moby *ignore);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const void *nav, const VEC4 *pos, int flag, float radius);
extern Moby *ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0(Moby *spawner, const VEC3 *from,
    const VEC3 *to, void *nav, Moby *parent);
extern int ArenaAmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern void ArenaAmoeboidSmall_Explode__FP4Moby(Moby *moby);
extern void ArenaAmoeboid_BooParrent__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ unsigned int CountBuds(const Moby *parent)
{
    const AmoeboidState *state = parent->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < MAX_BUDS; i++) {
        if (state->buds[i].moby != 0)
            count++;
    }
    return count;
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.65661287e-10f);
}

static __inline__ void AddScaled(VEC4 *dst, const VEC4 *dir, float scale)
{
    dst->x += dir->x * scale;
    dst->y += dir->y * scale;
    dst->z += dir->z * scale;
}

static __inline__ void SubScaled(VEC3 *dst, const VEC4 *dir, float scale)
{
    dst->x -= dir->x * scale;
    dst->y -= dir->y * scale;
    dst->z -= dir->z * scale;
}

static __inline__ void Add(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void CopyPos(VEC3 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void Update__25ArenaAmoeboidSmall_Spewedf(ArenaAmoeboidSmall_Spewed *self, float dt)
{
    CollSurfaceInfo info;
    VEC3 normal;
    float hit;
    Moby *moby = self->machine->moby;
    SpewedData *data = self->machine->data;
    SmallParams *params = moby->params;
    SmallState *state = moby->state;
    float step = 16.0f * (1.0f / 25.0f);

    if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hit, &info,
            &moby->pos, &moby->forward, step, 40, 0, data->parent, 0, 0)
        || MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(&hit, &normal,
            &info, &moby->pos, 0.4f, 41, 1, data->parent)) {
        float weight = CountBuds(state->parent) * params->budWeight;

        if (info.kind == 2) {
            MobyType *type = info.moby->type;

            if (type->damage != 0) {
                float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0xDA8A5F6D, 0x93C7BC70, G_levelId,
                    GLOBALVARS_IsInReplayMode__Fv());
                int attack = ENEMYSTATS_GetAttackType__FUiUiUib(0xDA8A5F6D, 0x93C7BC70, G_levelId,
                    GLOBALVARS_IsInReplayMode__Fv());
                int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0xDA8A5F6D, 0x93C7BC70, G_levelId,
                    GLOBALVARS_IsInReplayMode__Fv());

                type->damage(info.moby, damage, attack, strength, &moby->pos, &moby->forward, moby);
            }
        }
        if (CountBuds(state->parent) < MAX_BUDS
            && Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(params, &moby->pos, 1, 0.75f)
            && RandRange(0.0f, weight) < params->budChance) {
            VEC3 from;
            VEC3 to;
            VEC3 offset;
            Moby *bud;

            memset(&offset, 0, sizeof(offset));
            SubScaled(&offset, &moby->up, 0.25f);
            offset.y = 0.75f;
            CopyPos(&from, &moby->pos);
            Add(&from, &from, &offset);
            Add(&to, &from, &offset);
            bud = ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0(state->spawner, &from, &to, params,
                state->parent);
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            if (bud != 0 && !ArenaAmoeboidSmall_AddController__FP4Moby(bud))
                MOBY_DestroyMoby__FP4MobybN21(bud, 1, 1, 1);
        } else {
            state->parent = 0;
            ArenaAmoeboidSmall_Explode__FP4Moby(moby);
            ArenaAmoeboid_BooParrent__FP4Moby(state->spawner);
        }
    } else {
        AddScaled(&moby->pos, &moby->up, step);
        data->riseSpeed += -(14.4f * (1.0f / 25.0f) * (1.0f / 25.0f));
        moby->pos.y += data->riseSpeed;
    }
}
