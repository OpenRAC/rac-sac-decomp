/* Level08Hatch_Term__FP4Moby -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the hatch out of the dynamic collision grid, blows it up with two
 * explosions, shrapnel, a camera shake and a sound, destroys its back side and
 * keeps it from coming back after a checkpoint.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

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

typedef struct HatchParams {
    Moby *back;                     /* 0x00 */
    Moby *wave;                     /* 0x04 */
} HatchParams;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    HatchParams *params;                /* 0x54 */
    GridEntry *state;               /* 0x58 */
};

extern WorldGrid G_dynaGrid[];
extern SOUND_ASSET_HANDLE D_L22_003C1F98;

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, unsigned int index);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char channel, int flags);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float a, float b, float c, float d, float e, float f);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

extern const VEC3 D_L22_002BB110;
extern const VEC3 D_L22_002BB120;
extern const VEC3 D_L22_002BB130;

static __inline__ void ReleaseEntry(WorldGrid *grid, GridEntry *entry)
{
    if (entry->handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->handle);
        entry->handle = 0xFFFF;
    }
}

void Level08Hatch_Term__FP4Moby(Moby *self)
{
    HatchParams *params = self->params;
    GridEntry *entry = self->state;
    VEC3 pos;

    ReleaseEntry(&G_dynaGrid[entry->grid], entry);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L22_002BB110);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &pos);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L22_002BB120);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &pos);
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0x7419B11C);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &self->matrix, &D_L22_002BB130);
    CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(&pos, 25.0f, 625.0f, 90.0f, 8.0f, 10.0f, 0.5f);
    if (params->back != 0)
        MOBY_DestroyMoby__FP4MobybN21(params->back, 1, 1, 1);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1F98, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
