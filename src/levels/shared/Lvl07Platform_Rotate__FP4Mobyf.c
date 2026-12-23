/* Lvl07Platform_Rotate__FP4Mobyf -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a platform about its vertical axis from its original placement, and
 * carries the gadget bots standing on it along.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4 __attribute__((aligned(16)));

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern MATRIX4 *VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);
extern unsigned int GadgetBot_FindBotsOnMoby__FP4MobyPP4MobyUiff(Moby *moby, Moby **bots, unsigned int max,
                                                                float height, float radius);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in,
                                                                   const MATRIX3 *rotation);
extern void Lvl07Platform_Moved__FP4Moby(Moby *moby);
extern void MOBY_Moved__FP4Moby(Moby *moby);

void Lvl07Platform_Rotate__FP4Mobyf(Moby *self, float angle)
{
    Moby *bots[3];
    MATRIX4 local[3];
    MATRIX4 inverse;
    MATRIX3 rotation;
    unsigned int count;
    unsigned int i;
    const MATRIX4 *original = LEVEL_GetBackupMobyMatrix__FPC4Moby(self);

    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&inverse, &self->matrix);
    count = GadgetBot_FindBotsOnMoby__FP4MobyPP4MobyUiff(self, bots, 3, 10.0f, 10.0f);
    for (i = 0; i < count; i++)
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&local[i], &bots[i]->matrix, &inverse);

    VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, original, &rotation);
    Lvl07Platform_Moved__FP4Moby(self);

    for (i = 0; i < count; i++) {
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&bots[i]->matrix, &local[i], &self->matrix);
        MOBY_Moved__FP4Moby(bots[i]);
    }
}
