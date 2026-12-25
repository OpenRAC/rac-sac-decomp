/* Update__21Doppleganger_Knucklesf -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the awake flag, swaps three pairs of model groups in the visibility mask, each once
 * the animation has reached its time, then runs the base state.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char awake;                    /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;               /* 0x58 */
    char pad_5C[0x18];
    unsigned short groupMask;               /* 0x74 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} State;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int clear);
extern void Update__17KnucklesKnockbackf(State *self, float dt);

/* Sets the mask bit of one group and clears the bit of another. */
static __inline__ void SwapGroups(unsigned short *mask, unsigned char set, unsigned char cleared)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, set, 0);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, cleared, 1);
}

void Update__21Doppleganger_Knucklesf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    float time;

    moby->state->awake = 1;
    time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    if (time >= 24.0f / 30.0f)
        SwapGroups(&moby->groupMask, 2, 4);
    if (time >= 17.0f / 30.0f)
        SwapGroups(&moby->groupMask, 1, 5);
    if (time >= 13.0f / 30.0f)
        SwapGroups(&moby->groupMask, 0, 3);
    Update__17KnucklesKnockbackf(self, dt);
}
