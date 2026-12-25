/* SecurityConsole_Term__FP4Moby -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the console out of the collision grid. Unless its state flag at 0x0C is set,
 * it explodes with shrapnel, sparks and a sound and clears the timer of the bomb
 * placed at it. The console does not come back after a checkpoint. The results of
 * the shrapnel and sound calls are not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ConsoleState {
    unsigned short gridEntry;       /* 0x00 */
    char pad_02;
    unsigned char grid;             /* 0x03 */
    char pad_04[0x04];
    struct Moby *bomb;              /* 0x08 */
    unsigned char field_0C;         /* 0x0C */
} ConsoleState;

typedef struct Moby {
    float matrix[3][4];             /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ConsoleState *state;            /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x08];
    float timer;                    /* 0x70 */
} Moby;

typedef struct SoundHandle SoundHandle;

extern WorldGrid G_dynaGrid[];
extern SoundHandle D_L13_003A1A68;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);
extern int ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const Moby *matrix, unsigned int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ void Release(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

void SecurityConsole_Term__FP4Moby(Moby *self)
{
    ConsoleState *state = self->state;

    Release(&G_dynaGrid[state->grid], &state->gridEntry);
    if (state->field_0C == 0) {
        self->flags |= 0x20;
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(self, 0x9A329A83);
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(self, 0x6765E503);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &self->pos);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L13_003A1A68, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        state->bomb->timer = 0.0f;
    }
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
