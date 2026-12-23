/* End__20Doppleganger_Respawn -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the respawn: makes the enemy vulnerable again and hands it back to its
 * enemy controller.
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

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;                       /* 0x34 */
} Navigate;

typedef struct DopplegangerParams {
    Navigate navigate;                      /* 0x00 */
} DopplegangerParams;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct DopplegangerState {
    float health;                           /* 0x00 */
    const VMethod *vtable;                  /* 0x04 */
    char pad_08[0x34];
    unsigned char controllerSlot;           /* 0x3C */
    unsigned char meshGroup;                /* 0x3D */
    char pad_3E[2];
    int field_40;                           /* 0x40 */
    char pad_44[0x58];
    unsigned char leftPath;                 /* 0x9C */
} DopplegangerState;

static __inline__ void ChangeStatus(DopplegangerState *state, int mask, int value)
{
    state->vtable[2].func((char *)state + state->vtable[2].delta, mask, value);
}

typedef struct StateMachine {
    char pad_00[0xC];
    struct RespawnData *data;            /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct RespawnConfig {
    unsigned int moveAnim;                  /* 0x00 */
    char pad_04[4];
    unsigned char meshGroup;                /* 0x08 */
} RespawnConfig;

typedef struct Doppleganger_Respawn {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    const RespawnConfig *config;            /* 0x0C */
} Doppleganger_Respawn;

extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);

void End__20Doppleganger_Respawn(Doppleganger_Respawn *self)
{
    Moby *moby = self->machine->moby;
    DopplegangerState *state = moby->state;
    DopplegangerParams *params = moby->params;

    ChangeStatus(state, ~8, 0);
    state->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(params->navigate.controller, moby,
        &params->navigate, 0.5f, 0.5f);
    state->leftPath = 1;
    state->field_40 = 0;
}
