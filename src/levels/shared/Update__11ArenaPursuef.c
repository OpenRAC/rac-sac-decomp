/* Update__11ArenaPursuef -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Navigates towards the target, breaks the breakable objects on the way and runs the
 * common behavior update.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct PursueParams {
    char pad_00[0xC];
    unsigned int breakRadius; /* 0x0C */
    const void *navigate;     /* 0x10 */
    const void *spring;       /* 0x14 */
} PursueParams;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    float *speed;     /* 0x0C */
    Moby *moby;       /* 0x10 */
    char slowMotion[0x14]; /* 0x14 */
    char mover[4];    /* 0x28 */
} ArenaStateMachine;

typedef struct ArenaPursue {
    int unk_00;
    ArenaStateMachine *machine; /* 0x04 */
    char pad_08[8];
    void *navigate;             /* 0x10 */
    const PursueParams *params; /* 0x14 */
} ArenaPursue;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void func_L03_155930(Moby *moby, void *navigate, const VEC4 *pos);
extern int Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(float *speed, Moby *moby, void *navigate, const void *params, const void *spring, const void *slowMotion, void *mover);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern void Update__13ArenaBehaviorf(ArenaPursue *self, float dt);

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

void Update__11ArenaPursuef(ArenaPursue *self, float dt)
{
    ArenaStateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    float *speed = machine->speed;
    void *mover = machine->mover;
    const void *slowMotion = machine->slowMotion;
    VEC4 goal;

    SetPoint(&goal, ENEMYTARGET_GetTargetPos__FUi(0));
    func_L03_155930(moby, self->navigate, &goal);
    Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(speed, moby, self->navigate, self->params->navigate, self->params->spring, slowMotion, mover);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, (float)self->params->breakRadius, (float)self->params->breakRadius, 0);
    Update__13ArenaBehaviorf(self, dt);
}
