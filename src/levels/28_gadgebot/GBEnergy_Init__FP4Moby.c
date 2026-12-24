/* GBEnergy_Init__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the targets and sounds of the energy manager. As in the retail code,
 * the loop marks all four bolts active and the last one is cleared afterwards.
 */

typedef struct EnergyTarget {
    struct Moby *moby;                      /* 0x00 */
    void *check;                            /* 0x04 */
} EnergyTarget;

typedef struct SoundHandle {
    int id;
} SoundHandle;

typedef struct EnergyState {
    char pad_000[0x228];
    EnergyTarget targets[4];                /* 0x228 */
    unsigned int targetCount;               /* 0x248 */
    SoundHandle sounds[3];                  /* 0x24C */
    unsigned char active[4];                /* 0x258 */
} EnergyState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    EnergyState *state;                     /* 0x58 */
} Moby;

extern SoundHandle G_invalidSoundHandle;

int GBEnergy_Init__FP4Moby(Moby *self)
{
    EnergyState *state = self->state;
    unsigned int i;

    self->phase = 0;
    state->targetCount = 0;
    for (i = 0; i < 4; i++) {
        state->targets[i].moby = 0;
        state->targets[i].check = 0;
        state->active[i] = 1;
    }
    for (i = 0; i < 3; i++) {
        state->sounds[i] = G_invalidSoundHandle;
    }
    state->active[3] = 0;
    return 1;
}
