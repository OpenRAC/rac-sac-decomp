/* DanceRose_ClankRoseOnCountess__FP4MobyT0 -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches Clank's rose to the countess: explodes it late in her animation,
 * blinks it, and places it on one of her bones with a fixed tilt.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct RoseState {
    char pad_00[0x49];
    unsigned char exploded;         /* 0x49 */
} RoseState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    RoseState *state;               /* 0x58 */
} Moby;

extern const MATRIX4 D_L07_00299098;
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag, int t);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *m, const MATRIX3 *rotation);
extern void DanceRose_Explode__FP4Moby(Moby *self);
extern void DanceRose_UpdateBlink__FP4Moby(Moby *self);

void DanceRose_ClankRoseOnCountess__FP4MobyT0(Moby *countess, Moby *rose)
{
    MATRIX4 bone;
    MATRIX3 rotation;

    if (!rose->state->exploded && MOBY_GetMobyAnimTime__FPC4Moby(countess) >= 3.7f) {
        DanceRose_Explode__FP4Moby(rose);
    }
    DanceRose_UpdateBlink__FP4Moby(rose);
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(countess, &bone, 7, 1, 0);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&rose->matrix, &D_L07_00299098, &bone);
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (const VEC3 *)&rose->matrix.row[0], -0.785398185f);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&rose->matrix, &rose->matrix, &rotation);
}
