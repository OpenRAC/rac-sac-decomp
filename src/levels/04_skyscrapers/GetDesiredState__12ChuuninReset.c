/* GetDesiredState__12ChuuninReset -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the state that follows the reset.  Outside the idle mode the moby is put
 * back at its home position first, once its animation is done or the player has
 * come back into the trigger area.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ChuuninParams {
    char pad_00[0x10];
    struct Trigger *trigger;                /* 0x10 */
    char pad_14[0x28];
    struct Trigger *resetTrigger;           /* 0x3C */
} ChuuninParams;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct Attack {
    char pad_00[0x10];
    int timers[2];                          /* 0x10 */
    unsigned char phase;                    /* 0x18 */
    unsigned char active;                   /* 0x19 */
} Attack;

typedef struct ChuuninState {
    char pad_000[0x34];
    State idle;                             /* 0x034 */
    char pad_040[0x64];
    Attack attack;                          /* 0x0A4 */
    char pad_0C0[0x50];
    State state_110;                        /* 0x110 */
    State reset;                            /* 0x11C */
    State state_128;                        /* 0x128 */
    char pad_134[0x1C];
    State state_150;                        /* 0x150 */
    char pad_15C[0x50];
    VEC3 home;                              /* 0x1AC */
} ChuuninState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    ChuuninParams *params;                  /* 0x54 */
    ChuuninState *state;                    /* 0x58 */
};

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetId;                  /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int target, const struct Trigger *trigger);

/* The reset trigger, or the general one when there is none. */
static __inline__ int IsPlayerInside(const ChuuninParams *params)
{
    const struct Trigger *trigger = params->resetTrigger;

    if (trigger == 0) trigger = params->trigger;
    return ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(g_pActivePlayer->targetId, trigger);
}

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void ResetAttack(Attack *self)
{
    unsigned int i;

    for (i = 0; i < 2; i++)
        self->timers[i] = 0;
    self->active = 0;
}

static __inline__ void SetPhase(Attack *self, int phase)
{
    self->phase = phase;
}

State *GetDesiredState__12ChuuninReset(State *self)
{
    Moby *moby = self->machine->moby;
    ChuuninParams *params = moby->params;
    ChuuninState *state = moby->state;

    if (moby->mode == 0) {
        return &state->idle;
    } else if (moby->mode == 1) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            CopyVec3(&moby->pos, &state->home);
            return &state->state_110;
        }
    } else if (moby->mode == 2) {
        if (IsPlayerInside(params)) {
            ResetAttack(&state->attack);
            SetPhase(&state->attack, 3);
            CopyVec3(&moby->pos, &state->home);
            return &state->state_150;
        }
    } else if (moby->mode == 3) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            CopyVec3(&moby->pos, &state->home);
            return &state->state_128;
        }
    }
    return self;
}
