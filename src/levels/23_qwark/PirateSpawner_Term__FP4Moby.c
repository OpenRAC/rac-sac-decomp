/* PirateSpawner_Term__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives back the grid entry held by the pirate spawner and stops its positional
 * sound when the handle is still valid.
 *
 * Adapted from rac-sac-decomp src/levels/27_qwarkdam/DamLeak_Term__FP4Moby.c.
 */

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct PirateSpawnerState {
    unsigned short gridEntry;       /* 0x00 */
    char pad_02;
    unsigned char gridIndex;        /* 0x03 */
    char pad_04[0x1C];
    unsigned int sound;             /* 0x20 */
} PirateSpawnerState;

typedef struct Moby {
    char pad_00[0x58];
    PirateSpawnerState *state;           /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ void RemoveGridEntry(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

void PirateSpawner_Term__FP4Moby(Moby *moby)
{
    PirateSpawnerState *state = moby->state;

    RemoveGridEntry(&G_dynaGrid[state->gridIndex], &state->gridEntry);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 0);
        state->sound = G_invalidSoundHandle;
    }
}
