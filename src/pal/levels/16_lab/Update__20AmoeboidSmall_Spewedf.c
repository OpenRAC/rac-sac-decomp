/* Update__20AmoeboidSmall_Spewedf -- 1120 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a spewed small amoeboid forward under gravity. When it hits something it
 * damages it, then either buds into a walking amoeboid or explodes.
 *
 * The height of the bud offset is computed and then replaced by a fixed value before
 * it is read; the original code performs both stores.
 */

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

typedef struct Navigate {
    char pad_00[0x34];
    float budChance;                /* 0x34 */
    float crowding;                 /* 0x38 */
    Moby *field_3C;                 /* 0x3C */
    Moby *controller;               /* 0x40 */
    unsigned char field_44;         /* 0x44 */
    unsigned char field_45;         /* 0x45 */
    char pad_46[2];
    Moby *field_48;                 /* 0x48 */
    char pad_4C[8];
    unsigned int maxEnemies;        /* 0x54 */
} Navigate;

/* One enemy the controller keeps track of. */
typedef struct EnemySlot {
    int moby;                       /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct MobyType {
    char pad_00[0x20];
    void (*damage)(Moby *moby, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source); /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
} MobyType;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    Navigate *nav;                  /* 0x54 */
    void *vars;                     /* 0x58 */
};

typedef struct AmoeboidSmallVars {
    char pad_00[0x228];
    Moby *parent;                   /* 0x228 */
} AmoeboidSmallVars;

typedef struct SpewedParams {
    Moby *spewer;                   /* 0x00 */
    float fallSpeed;                /* 0x04 */
} SpewedParams;

typedef struct StateMachine {
    char pad_00[0xC];
    SpewedParams *params;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct AmoeboidSmall_Spewed {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} AmoeboidSmall_Spewed;

typedef struct CollSurfaceInfo {
    VEC4 pos;                       /* 0x00 */
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern int G_levelId;

extern int rand(void);
extern Moby *AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(Moby *parent, const VEC3 *from, const VEC3 *to, Navigate *nav, Moby *controller, Moby *b, Moby *c, int flag1, int flag2, unsigned int max, int flag3);
extern void AmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern void *memset(void *dst, int value, unsigned int size);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC4 *from, const VEC4 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(float *hit, VEC3 *point, CollSurfaceInfo *info, const VEC4 *center, float radius, int a, int b, Moby *ignore);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *nav, const VEC4 *pos, int flag, float radius);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void AmoeboidSmall_Explode__FP4Moby(Moby *moby);
extern void Amoeboid_BooParrent__FP4Moby(Moby *moby);

static __inline__ unsigned int CountEnemies(Moby *controller)
{
    unsigned int count = 0;
    unsigned int i;
    EnemySlot *slots = controller->vars;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby != 0) {
            count++;
        }
    }
    return count;
}

/* Tells whether the controller can take another enemy. */
static __inline__ int HasRoom(Moby *controller, unsigned int max)
{
    return CountEnemies(controller) < max;
}

static __inline__ float RandRange(float min, float max)
{
    return min + (max - min) * (rand() * 4.65661287e-10f);
}

static __inline__ void Copy(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void SubScaled(VEC3 *out, const VEC4 *v, float s)
{
    out->x -= v->x * s;
    out->y -= v->y * s;
    out->z -= v->z * s;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

void Update__20AmoeboidSmall_Spewedf(AmoeboidSmall_Spewed *self, float dt)
{
    Moby *moby = self->machine->moby;
    SpewedParams *params = self->machine->params;
    Navigate *nav = moby->nav;
    AmoeboidSmallVars *vars = moby->vars;
    VEC4 *dir = &moby->up;
    CollSurfaceInfo info;
    VEC3 point;
    VEC3 from;
    VEC3 to;
    VEC3 offset;
    float hit;

    if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hit, &info, &moby->pos, dir, MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * (16.0f * (1.0f / 25.0f)), 0x28, 0, params->spewer, 0, 0)
        || MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(&hit, &point, &info, &moby->pos, 0.3f, 0x29, 1, params->spewer)) {
        float perEnemy = nav->crowding;
        int kind = info.kind;
        float crowd = CountEnemies(nav->controller) * perEnemy;

        if (kind == 2) {
            MobyType *type = info.moby->type;

            if (type->damage != 0 && type->id != 0xFD30C5D1) {
                float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0xD1054DAD, 0xA7A1E7BB, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int attack = ENEMYSTATS_GetAttackType__FUiUiUib(0xD1054DAD, 0xA7A1E7BB, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0xD1054DAD, 0xA7A1E7BB, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

                type->damage(info.moby, damage, attack, strength, &moby->pos, &moby->up, moby);
            }
        }
        if (HasRoom(nav->controller, nav->maxEnemies)
            && Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(nav, &moby->pos, 1, 0.75f)
            && RandRange(0.0f, crowd) < nav->budChance) {
            Moby *small;

            memset(&offset, 0, sizeof(offset));
            SubScaled(&offset, &moby->fwd, 0.25f);
            offset.y = 0.75f;
            Copy(&from, &moby->pos);
            Add(&from, &from, &offset);
            Add(&to, &from, &offset);
            small = AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(vars->parent, &from, &to, nav, nav->controller, nav->field_3C, nav->field_48, nav->field_44 != 0, nav->field_45 != 0, nav->maxEnemies, 0);
            if (small != 0) {
                AmoeboidSmall_AddController__FP4Moby(small);
            }
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        } else {
            AmoeboidSmall_Explode__FP4Moby(moby);
            Amoeboid_BooParrent__FP4Moby(vars->parent);
        }
    } else {
        AddScaled(&moby->pos, &moby->fwd, MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * (16.0f * (1.0f / 25.0f)));
        params->fallSpeed += -(14.4f * (1.0f / 25.0f) * (1.0f / 25.0f));
        moby->pos.y += params->fallSpeed;
    }
}
