/* Level08HatchBack_Term__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the hatch out of the dynamic collision grid, blows it into pieces with a
 * sound and keeps it from coming back after a checkpoint.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct GridEntry {
    unsigned short handle;          /* 0x00 */
    char pad_02;                    /* 0x02 */
    unsigned char grid;             /* 0x03 */
} GridEntry;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    GridEntry *state;               /* 0x58 */
};

extern WorldGrid G_dynaGrid[];
extern SOUND_ASSET_HANDLE D_L22_003C1FA0;

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, unsigned int index);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char channel, int flags);

static __inline__ void ReleaseEntry(WorldGrid *grid, GridEntry *entry)
{
    if (entry->handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->handle);
        entry->handle = 0xFFFF;
    }
}

void Level08HatchBack_Term__FP4Moby(Moby *self)
{
    GridEntry *entry = self->state;

    ReleaseEntry(&G_dynaGrid[entry->grid], entry);
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0x49604CBE);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1FA0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
