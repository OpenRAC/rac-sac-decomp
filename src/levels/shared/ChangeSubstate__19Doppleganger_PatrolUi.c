/* ChangeSubstate__19Doppleganger_PatrolUi -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the animation of the new patrol step, walking from a random frame or
 * pausing, and records the step.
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

typedef struct PatrolData {
    VEC3 target;                            /* 0x00 */
    float turnSpeed;                        /* 0x0C */
    float turnAngle;                        /* 0x10 */
    unsigned int substate;                  /* 0x14 */
} PatrolData;

typedef struct StateMachine {
    char pad_00[0xC];
    struct PatrolData *data;            /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct PatrolConfig {
    unsigned int moveAnim;                  /* 0x00 */
    unsigned int pauseAnim;                 /* 0x04 */
    const struct MoveConfig *move;          /* 0x08 */
} PatrolConfig;

typedef struct Doppleganger_Patrol {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    const PatrolConfig *config;             /* 0x0C */
    unsigned char backwards;                /* 0x10 */
    char pad_11[1];
    unsigned char node;                     /* 0x12 */
} Doppleganger_Patrol;

extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void ChangeSubstate__19Doppleganger_PatrolUi(Doppleganger_Patrol *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    PatrolData *data = self->machine->data;

    switch (substate) {
    case 0: {
        float start = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, self->config->moveAnim) * (rand() * (1.0f / 2147483648.0f));

        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->moveAnim, 0.125f, 0, 1, start);
        break;
    }
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->pauseAnim, 0.125f, 0, 1, 0.0f);
        break;
    }
    data->substate = substate;
}
