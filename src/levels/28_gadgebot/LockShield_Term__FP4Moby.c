/* LockShield_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the lock shield: gives back its entry in the grid of moving objects and
 * stops its positional sound when that is still playing.
 *
 * Adapted from rac-sac-decomp src/levels/28_gadgebot/LockShield_Deactivate__FP4Moby.c.
 */

typedef struct WorldGrid {
    char pad_00[0x60];
    void *entries;                          /* 0x60 */
    void *nodes;                            /* 0x64 */
} WorldGrid;

typedef struct LockShieldState {
    unsigned short gridEntry;               /* 0x00 */
    char pad_02[1];
    unsigned char grid;                     /* 0x03 */
    char pad_04[0x24 - 0x04];
    unsigned int sound;                     /* 0x24 */
} LockShieldState;

typedef struct Moby {
    char pad_00[0x58];
    LockShieldState *state;                 /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

static __inline__ void RemoveEntry(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

void LockShield_Term__FP4Moby(Moby *moby)
{
    LockShieldState *state = moby->state;

    RemoveEntry(&G_dynaGrid[state->grid], &state->gridEntry);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = G_invalidSoundHandle;
    }
}
