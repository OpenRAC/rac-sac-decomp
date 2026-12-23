/* ChangeSubstate__23Doppleganger_ReturnHomeUi -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a step of the walk home: the first one also sets the home position as
 * the target, and both play the walk at double speed from a random frame.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[8];
    struct MobyAnim *anim;                  /* 0x48 */
    char pad_4C[8];
    struct DopplegangerParams *params;      /* 0x54 */
    struct DopplegangerState *state;        /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} MobyAnim;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;                       /* 0x34 */
} Navigate;

typedef struct DopplegangerParams {
    Navigate navigate;                      /* 0x00 */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x8C];
    VEC3 homePos;                           /* 0x8C */
} DopplegangerState;

typedef struct ReturnHomeData {
    char pad_00[8];
    unsigned int substate;                  /* 0x08 */
} ReturnHomeData;

typedef struct StateMachine {
    char pad_00[0xC];
    struct ReturnHomeData *data;            /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct ReturnHomeConfig {
    char pad_00[0xC];
    unsigned char meshGroup;                /* 0x0C */
} ReturnHomeConfig;

typedef struct Doppleganger_ReturnHome {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    const ReturnHomeConfig *config;         /* 0x0C */
} Doppleganger_ReturnHome;

extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

/* Plays the walk at double speed from a random point of it. */
static __inline__ void PlayWalk(Moby *moby)
{
    float start = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 2) * (rand() * (1.0f / 2147483648.0f));

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, start);
    moby->anim->speed *= 2.0f;
}

void ChangeSubstate__23Doppleganger_ReturnHomeUi(Doppleganger_ReturnHome *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    ReturnHomeData *data = self->machine->data;
    DopplegangerParams *params = moby->params;
    DopplegangerState *state = moby->state;

    switch (substate) {
    case 0:
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(&params->navigate, &state->homePos, 1);
        PlayWalk(moby);
        break;
    case 1:
        PlayWalk(moby);
        break;
    }
    data->substate = substate;
}
