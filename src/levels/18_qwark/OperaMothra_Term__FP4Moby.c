/* OperaMothra_Term__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the mothra: gives back its entry in the dynamic grid, destroys the two mobys
 * attached to it and stops its two sounds.
 */

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Moby Moby;

typedef struct GridEntry {
    unsigned short handle;          /* 0x00 */
    char pad_02;
    unsigned char grid;             /* 0x03 */
} GridEntry;

typedef struct MothraState {
    char pad_00[8];
    GridEntry entry;                /* 0x08 */
    char pad_0C[0x158];
    Moby *field_164;                /* 0x164 */
    Moby *field_168;                /* 0x168 */
    char pad_16C[0x10];
    unsigned int sound;             /* 0x17C */
    unsigned int laserSound;        /* 0x180 */
} MothraState;

struct Moby {
    char pad_00[0x58];
    MothraState *state;             /* 0x58 */
};

extern WorldGrid G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

static __inline__ void Release(WorldGrid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void StopSound(unsigned int *sound)
{
    if (SOUND_IsHandleValid__FUi(*sound)) {
        SOUND_StopPositionalSound__FUib(*sound, 1);
        *sound = G_invalidSoundHandle;
    }
}

void OperaMothra_Term__FP4Moby(Moby *self)
{
    MothraState *state = self->state;

    Release(&G_dynaGrid[state->entry.grid], &state->entry.handle);
    if (state->field_164 != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->field_164, 1, 1, 1);
    }
    if (state->field_168 != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->field_168, 1, 1, 1);
    }
    StopSound(&state->sound);
    StopSound(&state->laserSound);
}
