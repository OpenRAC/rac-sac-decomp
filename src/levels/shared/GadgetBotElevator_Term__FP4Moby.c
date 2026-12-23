/* GadgetBotElevator_Term__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a gadget bot elevator: gives back its dynamic grid entry and
 * stops its positional sound.
 */
typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    unsigned short entry;       /* 0x00 */
    char pad_02;
    unsigned char grid;         /* 0x03 */
    char pad_04[0x8];
    unsigned int sound;         /* 0x0C */
} GadgetBotElevatorState;

typedef struct {
    char pad_00[0x58];
    GadgetBotElevatorState *state;  /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

static __inline__ void Release(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

void GadgetBotElevator_Term__FP4Moby(Moby *self)
{
    GadgetBotElevatorState *state = self->state;

    Release(&G_dynaGrid[state->grid], &state->entry);
    if (state->sound != 0) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = 0;
    }
}
