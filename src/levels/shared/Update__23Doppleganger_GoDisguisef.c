/* Update__23Doppleganger_GoDisguisef -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the change into the disguise; each of its three model groups replaces the
 * real one at its moment of the animation.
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

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);
extern void Update__12PlayAnimTurnf(Doppleganger_GoDisguise *self, float dt);

static __inline__ void SwapGroups(unsigned short *mask, int shown, int hidden)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, shown, 1);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, hidden, 0);
}

void Update__23Doppleganger_GoDisguisef(Doppleganger_GoDisguise *self, float dt)
{
    Moby *moby = self->machine->moby;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (time >= 1.3f)
        SwapGroups(&moby->groupMask, 2, 4);
    if (time >= 40.0f / 30.0f)
        SwapGroups(&moby->groupMask, 1, 5);
    if (time >= 28.0f / 30.0f)
        SwapGroups(&moby->groupMask, 0, 3);
    Update__12PlayAnimTurnf(self, dt);
}
