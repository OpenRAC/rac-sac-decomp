/* Lvl02Zapper_Term__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the zapper's electric arcs, stops its sound and takes it out of the
 * dynamic world grid.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* A moby's entry in the dynamic world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const struct Moby *owner;       /* 0x04 */
} WorldGridIntersectResult;

typedef struct ZapperState {
    int mode;                       /* 0x00 */
    WorldGridIntersectResult entry; /* 0x04 */
    struct Electric_Data *arcs[3];  /* 0x0C */
    VEC3 emitter;                   /* 0x18 */
    char pad_24[0xC];
    int unk_30;                     /* 0x30 */
    unsigned int sound;             /* 0x34 */
} ZapperState;

typedef struct Moby {
    char pad_00[0x58];
    ZapperState *state;             /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

static __inline__ void RemoveEntry(WorldGrid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *handle);
        *handle = 0xFFFF;
    }
}

void Lvl02Zapper_Term__FP4Moby(Moby *self)
{
    ZapperState *state = self->state;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (state->arcs[i])
            Electric_FreePooledData__FP13Electric_Data(state->arcs[i]);
    }
    if (state->sound)
        SOUND_StopPositionalSound__FUib(state->sound, 1);
    RemoveEntry(&G_dynaGrid[state->entry.grid], &state->entry.handle);
}
