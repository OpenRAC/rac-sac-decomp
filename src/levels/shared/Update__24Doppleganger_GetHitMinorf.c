/* Update__24Doppleganger_GetHitMinorf -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the minor hit reaction; while the disguise comes off, each of its three
 * model groups is swapped for the real one at its moment of the animation.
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
    char pad_08[0xC];
    unsigned char revealed;         /* 0x14 */
} Doppleganger_GetHitMinor;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);
extern void Update__17ReallyBasicGetHitf(Doppleganger_GetHitMinor *self, float dt);

static __inline__ void SwapGroups(unsigned short *mask, int hidden, int shown)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, hidden, 0);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, shown, 1);
}

void Update__24Doppleganger_GetHitMinorf(Doppleganger_GetHitMinor *self, float dt)
{
    Moby *moby = self->machine->moby;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (!self->revealed) {
        if (time >= 0.8f)
            SwapGroups(&moby->groupMask, 2, 4);
        if (time >= 17.0f / 30.0f)
            SwapGroups(&moby->groupMask, 1, 5);
        if (time >= 13.0f / 30.0f)
            SwapGroups(&moby->groupMask, 0, 3);
    }
    Update__17ReallyBasicGetHitf(self, dt);
}
