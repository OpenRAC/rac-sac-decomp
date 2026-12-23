/* NightWatchmanShared_Explode__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows a night watchman up: spawns his shrapnel, a firecracker effect at the
 * middle of his body, and plays the sound of the explosion.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                /* 0x00: right, up, forward, position */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x24];
    unsigned int flags;         /* 0x64 */
} Moby;

extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC4 *pos,
    float volume, float pitch, int flag, float unk_5, float unk_6, float unk_7);

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *offset, float scale)
{
    out->x = base->x + offset->x * scale;
    out->y = base->y + offset->y * scale;
    out->z = base->z + offset->z * scale;
}

void NightWatchmanShared_Explode__FP4Moby(Moby *self)
{
    VEC3 center;

    self->flags |= 0x20;
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0x0E154F91);
    AddScaled(&center, &self->matrix.row[3], &self->matrix.row[1], 0.5f);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x16, &center);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x0E154F91, 0xA23CAF5C, &self->matrix.row[3], 1.0f, 1.0f, 1,
                                                  1.0f, 1.0f, 1.0f);
}
