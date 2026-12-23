/* Update__17ChuuninRepositionf -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks what stands in the way, starts the reset state when it can run, and walks
 * to the assigned point; close enough to it, the owner's first field is cleared.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct State State;
typedef struct Moby Moby;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
    State *previous;                        /* 0x08 */
    int *owner;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

struct State {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
};

typedef struct ChuuninParams {
    float x;                                /* 0x00 */
    float z;                                /* 0x04 */
} ChuuninParams;

typedef struct ChuuninState {
    char pad_000[0x20];
    StateMachine machine;                   /* 0x020 */
    char pad_034[0xE8];
    State reset;                            /* 0x11C */
} ChuuninState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    ChuuninParams *params;                  /* 0x54 */
    ChuuninState *state;                    /* 0x58 */
};

extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern int CanActivate__12ChuuninReset(State *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Update__20BasicNavigateToPointf(State *self, float dt);

static __inline__ Moby *GetMoby(const State *self)
{
    return self->machine->moby;
}

/* In the ground plane. */
static __inline__ float DistanceSquared(const ChuuninParams *to, const VEC3 *from)
{
    float dx = to->x - from->x;
    float dz = to->z - from->z;

    return dx * dx + dz * dz;
}

void Update__17ChuuninRepositionf(State *self, float dt)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    int *owner = machine->owner;
    ChuuninState *state = moby->state;
    ChuuninParams *params = moby->params;
    State *reset = &state->reset;

    GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 0.5f, 0);
    if (CanActivate__12ChuuninReset(reset)) {
        StateMachine *own = &state->machine;

        if (own->current != reset)
            SetActiveState__12StateMachineP5State(own, reset);
    }
    Update__20BasicNavigateToPointf(self, dt);
    if (DistanceSquared(params, &GetMoby(self)->pos) <= 1.0f)
        *owner = 0;
}
