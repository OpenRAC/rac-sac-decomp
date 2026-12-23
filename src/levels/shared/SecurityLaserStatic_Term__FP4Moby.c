/* SecurityLaserStatic_Term__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts a static security laser down: stops its beam while it is firing,
 * stops its sound and takes its entry out of the dynamic world grid.
 */

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct SecurityLaserState {
    char pad_00[4];
    unsigned short entry;           /* 0x04 */
    char pad_06;
    unsigned char grid;             /* 0x07 */
    char pad_08[4];
    char beam[0x114];               /* 0x0C */
    unsigned int sound;             /* 0x120 */
} SecurityLaserState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    SecurityLaserState *state;      /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int fade);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);

static __inline__ void RemoveEntry(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

void SecurityLaserStatic_Term__FP4Moby(Moby *self)
{
    SecurityLaserState *state = self->state;

    if (self->phase == 1)
        SecurityLaserBeam_Stop__FP17SecurityLaserBeam(state->beam);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = G_invalidSoundHandle;
    }
    RemoveEntry(&G_dynaGrid[state->grid], &state->entry);
}
