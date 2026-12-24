/* SecurityLaserOmni_Term__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates an omnidirectional security laser: stops its beams when they are on,
 * stops its sound and takes it out of the world grid.
 */

typedef struct Moby {
    char pad_00[0x30];
    float pos[4];                   /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct SecurityLaserBeam {
    char pad_000[0x130];
} SecurityLaserBeam;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct SoundHandle {
    unsigned int id;                /* 0x00 */
} SoundHandle;

typedef struct SecurityLaserOmniState {
    char pad_00[4];
    SecurityLaserBeam *beams;       /* 0x04 */
    int beamCount;                  /* 0x08 */
    WorldGridIntersectResult link;  /* 0x0C */
    char pad_14[4];
    SoundHandle sound;              /* 0x18 */
} SecurityLaserOmniState;

extern WorldGrid G_dynaGrid[];
extern SoundHandle G_invalidSoundHandle;

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(void *beam);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

static __inline__ void RemoveStatic(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->cell != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->cell);
        link->cell = 0xFFFF;
    }
}

void SecurityLaserOmni_Term__FP4Moby(Moby *self)
{
    SecurityLaserOmniState *state = self->state;
    int i;

    for (i = 0; i < state->beamCount; i++) {
        SecurityLaserBeam *beam = &state->beams[i];

        if (self->phase == 1)
            SecurityLaserBeam_Stop__FP17SecurityLaserBeam(beam);
    }
    if (SOUND_IsHandleValid__FUi(state->sound.id)) {
        SOUND_StopPositionalSound__FUib(state->sound.id, 1);
        state->sound = G_invalidSoundHandle;
    }
    RemoveStatic(&G_dynaGrid[state->link.grid], &state->link);
}
