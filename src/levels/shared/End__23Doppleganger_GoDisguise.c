/* End__23Doppleganger_GoDisguise -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the change into the disguise: marks the doppleganger as disguised, shows
 * every model group of the disguise and hides the real ones.
 */

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed;         /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x58];
    DopplegangerState *state;       /* 0x58 */
    char pad_5C[0x18];
    unsigned short groupMask;       /* 0x74 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_GoDisguise {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} Doppleganger_GoDisguise;

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);

static __inline__ void SwapGroups(unsigned short *mask, int shown, int hidden)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, shown, 1);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, hidden, 0);
}

void End__23Doppleganger_GoDisguise(Doppleganger_GoDisguise *self)
{
    Moby *moby = self->machine->moby;

    moby->state->revealed = 0;
    SwapGroups(&moby->groupMask, 2, 4);
    SwapGroups(&moby->groupMask, 1, 5);
    SwapGroups(&moby->groupMask, 0, 3);
}
