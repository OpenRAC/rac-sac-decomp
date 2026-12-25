/* End__21Doppleganger_GoReveal -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the awake flag of the doppleganger and swaps its model groups in the visibility
 * mask: sets the bits of groups 0 to 2 and clears those of groups 3 to 5.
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

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int clear);

/* Sets the mask bit of one group and clears the bit of another. */
static __inline__ void SwapGroups(unsigned short *mask, unsigned char set, unsigned char cleared)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, set, 0);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, cleared, 1);
}

void End__21Doppleganger_GoReveal(State *self)
{
    Moby *moby = self->machine->moby;

    moby->state->awake = 1;
    SwapGroups(&moby->groupMask, 2, 4);
    SwapGroups(&moby->groupMask, 1, 5);
    SwapGroups(&moby->groupMask, 0, 3);
}
