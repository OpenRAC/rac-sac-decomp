/* GBEnergy_RemoveTarget__FUi -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a target of the energy manager by its handle; the last entry
 * takes its place.
 */

typedef struct EnergyTarget {
    struct Moby *moby;                      /* 0x00 */
    void *check;                            /* 0x04 */
} EnergyTarget;

typedef struct EnergyState {
    char pad_000[0x228];
    EnergyTarget targets[4];                /* 0x228 */
    unsigned int targetCount;               /* 0x248 */
    int sounds[3];                          /* 0x24C */
    unsigned char active[4];                /* 0x258 */
} EnergyState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    EnergyState *state;                     /* 0x58 */
} Moby;

extern Moby *D_L28_00204E4C;

int GBEnergy_RemoveTarget__FUi(unsigned int handle)
{
    EnergyState *state;
    unsigned int index;

    if (D_L28_00204E4C == 0) {
        return 0;
    }
    state = D_L28_00204E4C->state;
    if (state->targetCount == 0) {
        return 0;
    }
    index = (handle - (unsigned int)state->targets) / sizeof(EnergyTarget);
    state->targetCount--;
    state->targets[index].moby = state->targets[state->targetCount].moby;
    state->targets[index].check = state->targets[state->targetCount].check;
    state->targets[state->targetCount].moby = 0;
    state->targets[state->targetCount].check = 0;
    return 1;
}
