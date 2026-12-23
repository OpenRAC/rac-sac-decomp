/* CanActivate__23Doppleganger_ReturnHome -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the enemy may walk home: it wears the right mesh, has left its
 * post, has no patrol path and is not alarmed.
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

typedef struct DopplegangerParams {
    char pad_00[0x40];
    const void *path;                       /* 0x40 */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char meshGroup;                /* 0x3D */
    char pad_3E[0x16];
    unsigned int alertLevel;                /* 0x54 */
    char pad_58[0x44];
    unsigned char leftPath;                 /* 0x9C */
} DopplegangerState;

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

static __inline__ int IsCalm(unsigned int alertLevel)
{
    return alertLevel < 2;
}

unsigned char CanActivate__23Doppleganger_ReturnHome(Doppleganger_ReturnHome *self)
{
    long long result = 0;
    Moby *moby = self->machine->moby;
    DopplegangerParams *params = moby->params;
    DopplegangerState *state = moby->state;
    unsigned int alertLevel = state->alertLevel;

    if (state->meshGroup == self->config->meshGroup && state->leftPath && params->path == 0)
        result = IsCalm(alertLevel);
    return result;
}
