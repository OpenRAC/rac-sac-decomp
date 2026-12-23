/* Lvl02Bridge_Term__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the bridge out of the dynamic world grid and stops its sound.
 */

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct BridgeState {
    unsigned short handle;          /* 0x00 */
    char pad_02;
    unsigned char grid;             /* 0x03 */
    char pad_04[0x14];
    unsigned int sound;             /* 0x18 */
} BridgeState;

typedef struct Moby {
    char pad_00[0x58];
    BridgeState *state;             /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, unsigned int index);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ void Release(WorldGrid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *handle);
        *handle = 0xFFFF;
    }
}

void Lvl02Bridge_Term__FP4Moby(Moby *self)
{
    BridgeState *state = self->state;

    Release(&G_dynaGrid[state->grid], &state->handle);
    if (state->sound != 0)
        SOUND_StopPositionalSound__FUib(state->sound, 1);
}
