/* GBEnergy_AddTarget__FP4MobyPFP4MobyPC4VEC2f_b -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds an object and its circle test to the targets of the energy manager;
 * returns the new entry, or null without a manager or a free place.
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

EnergyTarget *GBEnergy_AddTarget__FP4MobyPFP4MobyPC4VEC2f_b(Moby *target, void *check)
{
    EnergyState *state;
    EnergyTarget *entry;

    if (D_L28_00204E4C == 0) {
        return 0;
    }
    state = D_L28_00204E4C->state;
    if (state->targetCount >= 4) {
        return 0;
    }
    state->targets[state->targetCount].moby = target;
    state->targets[state->targetCount].check = check;
    entry = &state->targets[state->targetCount];
    state->targetCount++;
    return entry;
}
