/* DanceSniper_Kill__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills the sniper: destroys it, throws its shrapnel, plays a sound and emits the
 * firecracker one unit above its position.
 * The height of the emission point is stored once by the copy and again when it is
 * raised. The handle that the sound call returns is dropped.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void DanceSniper_Kill__FP4Moby(Moby *self)
{
    VEC3 pos;

    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0xEFD5ABFC);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x0CB993CC, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    CopyVector(&pos, (const VEC3 *)&self->matrix.row[3]);
    pos.y += 1.0f;
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &pos);
}
