/* Begin__15OperaReposition -- 680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a place around the target: tries points at the configured distance, on
 * alternate sides of the line from the target to the enemy, until one has a
 * clear shot. Then starts the navigation to the last point tried.
 * The height of the rotated offset is cleared but never read. The results of
 * Navigate_MakeValidPos and Navigate_SetTargetPos are dropped.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate Navigate;

typedef struct EnemyBody {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} EnemyBody;

typedef struct EnemyVars {
    char pad_00[8];
    EnemyBody body;                 /* 0x08 */
    char pad_18[0x1C];
    unsigned int target;            /* 0x34 */
} EnemyVars;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    EnemyVars *vars;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct OperaRepositionConfig {
    float minDistanceSq;            /* 0x00 */
    float maxDistanceSq;            /* 0x04 */
    unsigned int numTries;          /* 0x08 */
    float distance;                 /* 0x0C */
    float arc;                      /* 0x10 */
    VEC3 muzzle;                    /* 0x14 */
} OperaRepositionConfig;

typedef struct OperaReposition {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[8];
    Navigate *navigate;             /* 0x10 */
    char pad_14[0xC];
    const OperaRepositionConfig *config;    /* 0x20 */
} OperaReposition;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int target);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int target, VEC3 *out);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);

extern float sqrtf(float x);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void Begin__20BasicNavigateToPoint(OperaReposition *self);

static __inline__ void MaskFlags(EnemyBody *body, int mask)
{
    int flags = body->flags;

    flags &= mask;
    body->flags = flags;
}

/* Tests the line of fire between two points, with flag 8 of the body set meanwhile. */
static __inline__ unsigned char IsShotClearWithFlag(EnemyBody *body, const VEC3 *from, const VEC3 *to)
{
    unsigned char clear;

    body->flags |= 8;
    clear = MobyUtil_IsShotClear__FPC4VEC3T0b(from, to, 0);
    MaskFlags(body, ~8);
    return clear;
}

static __inline__ void NormalizeXZ(VEC3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->z * v->z);

    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void SubXZ(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
}

static __inline__ void AddScaledXZ(VEC4 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

void Begin__15OperaReposition(OperaReposition *self)
{
    Moby *moby = self->machine->moby;
    EnemyVars *vars = moby->vars;
    const VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(vars->target);
    VEC3 direction;
    VEC4 place;
    float step;
    unsigned int i;

    SubXZ(&direction, (const VEC3 *)&moby->pos, target);
    NormalizeXZ(&direction);
    step = self->config->arc / (float)(self->config->numTries - 1);
    place.w = 0.0f;
    for (i = 0; i < self->config->numTries; i++) {
        float angle = step * (float)(i + 1);
        VEC3 offset;
        VEC3 muzzle;
        VEC3 aim;

        if (!(i & 1))
            angle = -angle;
        VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&offset, &direction, angle);
        offset.y = 0.0f;
        target = ENEMYTARGET_GetTargetPos__FUi(vars->target);
        AddScaledXZ(&place, target, &offset, self->config->distance);
        place.y = moby->pos.y;
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->navigate, &place, 0, 0);
        muzzle.x = place.x;
        muzzle.z = place.z;
        muzzle.y = moby->pos.y + self->config->muzzle.y;
        ENEMYTARGET_GetAimPos__FUiP4VEC3(vars->target, &aim);
        if (IsShotClearWithFlag(&vars->body, &muzzle, &aim))
            break;
    }
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, (const VEC3 *)&place, 1);
    Begin__20BasicNavigateToPoint(self);
}
