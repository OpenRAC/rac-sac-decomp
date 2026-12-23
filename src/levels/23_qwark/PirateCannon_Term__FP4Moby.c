/* PirateCannon_Term__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a pirate cannon: gives back its dynamic grid entry, keeps it from
 * respawning after the checkpoint and stops its positional sound.
 */
typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    unsigned short entry;       /* 0x00 */
    char pad_02;
    unsigned char grid;         /* 0x03 */
    char pad_04[0x98];
    unsigned int sound;         /* 0x9C */
} PirateCannonState;

typedef struct {
    char pad_00[0x58];
    PirateCannonState *state;   /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *self);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

static __inline__ void Release(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

void PirateCannon_Term__FP4Moby(Moby *self)
{
    PirateCannonState *state = self->state;

    Release(&G_dynaGrid[state->grid], &state->entry);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 0);
        state->sound = G_invalidSoundHandle;
    }
}
