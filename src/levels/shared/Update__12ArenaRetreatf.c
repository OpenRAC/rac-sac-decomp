/* Update__12ArenaRetreatf -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the enemy towards its retreat point, breaking the objects in its way.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate Navigate;
typedef struct AnimData AnimData;
typedef struct NavigateParams NavigateParams;
typedef struct NavSpring NavSpring;

typedef struct SlowMotion {
    char pad_00[0x14];
} SlowMotion;

typedef struct MobyMover {
    char pad_00[0x64];
} MobyMover;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} Moby;

typedef struct RetreatData {
    float fallSpeed;                /* 0x00 */
    VEC4 target;                    /* 0x04 */
    int moving;                     /* 0x14 */
} RetreatData;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    RetreatData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
    MobyMover mover;                /* 0x28 */
} ArenaStateMachine;

typedef struct ArenaRetreatConfig {
    const AnimData *anim;           /* 0x00 */
    float distance;                 /* 0x04 */
    unsigned int breakRadius;       /* 0x08 */
    const NavigateParams *navParams;/* 0x0C */
    const NavSpring *navSpring;     /* 0x10 */
} ArenaRetreatConfig;

typedef struct ArenaRetreat {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[0x8];
    Navigate *navigate;             /* 0x10 */
    const ArenaRetreatConfig *config;   /* 0x14 */
} ArenaRetreat;

extern int Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
    float *fallSpeed, Moby *moby, Navigate *navigate, const NavigateParams *params, const NavSpring *spring, const SlowMotion *slowMotion, MobyMover *mover);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float height, float length, unsigned int flags);
extern void Update__13ArenaBehaviorf(ArenaRetreat *self, float elapsed);

void Update__12ArenaRetreatf(ArenaRetreat *self, float elapsed)
{
    ArenaStateMachine *machine = self->machine;
    RetreatData *data = machine->data;
    Moby *moby = machine->moby;

    data->moving = Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
        &data->fallSpeed, moby, self->navigate, self->config->navParams, self->config->navSpring, &machine->slowMotion, &machine->mover);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->breakRadius, self->config->breakRadius, 0);
    Update__13ArenaBehaviorf(self, elapsed);
}
