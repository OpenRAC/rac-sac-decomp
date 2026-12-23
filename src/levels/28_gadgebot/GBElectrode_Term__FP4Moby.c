/* GBElectrode_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the electrode: gives back its entry in the grid of moving objects and
 * stops its positional sound when that is still playing.
 *
 * Adapted from rac-sac-decomp src/levels/28_gadgebot/LockShield_Deactivate__FP4Moby.c.
 */

typedef struct WorldGrid {
    char pad_00[0x60];
    void *entries;                          /* 0x60 */
    void *nodes;                            /* 0x64 */
} WorldGrid;

typedef struct GBElectrodeState {
    char pad_00[4];
    unsigned short gridEntry;               /* 0x04 */
    char pad_06[1];
    unsigned char grid;                     /* 0x07 */
    char pad_08[0x1C - 0x08];
    unsigned int sound;                     /* 0x1C */
} GBElectrodeState;

typedef struct Moby {
    char pad_00[0x58];
    GBElectrodeState *state;                /* 0x58 */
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

void GBElectrode_Term__FP4Moby(Moby *moby)
{
    GBElectrodeState *state = moby->state;

    RemoveEntry(&G_dynaGrid[state->grid], &state->gridEntry);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = G_invalidSoundHandle;
    }
}
