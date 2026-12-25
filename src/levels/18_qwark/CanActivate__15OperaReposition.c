/* CanActivate__15OperaReposition -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The enemy looks for another place when its target is too near, too far, or
 * hidden from its muzzle.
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

/* Tests the line of fire between two points, with flag 8 of one body set meanwhile. */
static __inline__ unsigned char IsShotBlocked(EnemyBody *body, const VEC3 *from, const VEC3 *to)
{
    unsigned char blocked;

    body->flags |= 8;
    blocked = MobyUtil_IsShotClear__FPC4VEC3T0b(from, to, 0) ^ 1;
    body->flags &= ~8;
    return blocked;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void TransformPoint(VEC3 *out, const Moby *moby, const VEC3 *v)
{
    AddScaled(out, (const VEC3 *)&moby->pos, (const VEC3 *)&moby->row[0], v->x);
    AddScaled(out, out, (const VEC3 *)&moby->row[1], v->y);
    AddScaled(out, out, (const VEC3 *)&moby->row[2], v->z);
}

static __inline__ float DistanceXZSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

int CanActivate__15OperaReposition(OperaReposition *self)
{
    Moby *moby = self->machine->moby;
    EnemyVars *vars = moby->vars;
    VEC3 muzzle;
    VEC3 aim;
    float distanceSq;

    TransformPoint(&muzzle, moby, &self->config->muzzle);
    ENEMYTARGET_GetAimPos__FUiP4VEC3(vars->target, &aim);
    distanceSq = DistanceXZSq(ENEMYTARGET_GetTargetPos__FUi(vars->target), (const VEC3 *)&moby->pos);
    if (distanceSq <= self->config->minDistanceSq || distanceSq >= self->config->maxDistanceSq)
        return 1;
    return IsShotBlocked(&vars->body, &muzzle, &aim);
}
