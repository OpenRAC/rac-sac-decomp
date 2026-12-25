/* End__24Doppleganger_GetHitMinor -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the minor hit reaction with every model group of the disguise hidden and
 * the real ones shown.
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

typedef struct Doppleganger_GetHitMinor {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} Doppleganger_GetHitMinor;

extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);

static __inline__ void SwapGroups(unsigned short *mask, int hidden, int shown)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, hidden, 0);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, shown, 1);
}

void End__24Doppleganger_GetHitMinor(Doppleganger_GetHitMinor *self)
{
    Moby *moby = self->machine->moby;

    SwapGroups(&moby->groupMask, 2, 4);
    SwapGroups(&moby->groupMask, 1, 5);
    SwapGroups(&moby->groupMask, 0, 3);
}
