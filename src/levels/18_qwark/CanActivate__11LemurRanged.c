/* CanActivate__11LemurRanged -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the ranged attack when the lemur is not already in it, its target is
 * more than ten units away with a clear line of fire, the lemur is on screen
 * and the cooldown has run out.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3 __attribute__((aligned(16)));

typedef struct EnemyBody {
    char pad_00[0x0C];
    unsigned short flags;           /* 0x0C */
} EnemyBody;

typedef struct EnemyVars {
    char pad_00[8];
    EnemyBody body;                 /* 0x08 */
    char pad_18[0x34 - 0x18];
    unsigned int target;            /* 0x34 */
} EnemyVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    EnemyVars *vars;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[4];
    struct LemurRanged *current;    /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct LemurRanged {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    float cooldown;                 /* 0x0C */
} LemurRanged;

extern float ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);
extern Moby *ENEMYTARGET_GetTargetMoby__FUi(unsigned int target);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);

/* Tests the line of fire between two points, with flag 8 of one body set meanwhile. */
static __inline__ unsigned char IsShotClearWithFlag(EnemyBody *body, const VEC3 *from, const VEC3 *to)
{
    unsigned char clear;

    body->flags |= 8;
    clear = MobyUtil_IsShotClear__FPC4VEC3T0b(from, to, 0);
    body->flags &= ~8;
    return clear;
}

int CanActivate__11LemurRanged(LemurRanged *self)
{
    Moby *moby = self->machine->moby;
    EnemyVars *vars = moby->vars;
    VEC3 targetPos;
    VEC3 pos;

    if (self->machine->current == self)
        return 0;
    if (ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(vars->target, &moby->pos) <= 100.0f)
        return 0;
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(ENEMYTARGET_GetTargetMoby__FUi(vars->target), &targetPos, 0, 0);
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(moby, &pos, 0, 0);
    if (!IsShotClearWithFlag(&vars->body, &pos, &targetPos))
        return 0;
    return GU_IsOnScreen__FPC4VEC3(&self->machine->moby->pos) && self->cooldown <= 0.0f;
}
