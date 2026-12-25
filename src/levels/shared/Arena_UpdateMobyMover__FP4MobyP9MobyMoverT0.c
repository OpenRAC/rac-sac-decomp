/* Arena_UpdateMobyMover__FP4MobyP9MobyMoverT0 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the moby that carries another one and stores the carried moby's
 * matrix relative to it.
 */

typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct MATRIX43 { float m[4][3]; } MATRIX43;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct MobyMover {
    Moby *parent;                   /* 0x00 */
    char pad_04[0x30];
    MATRIX43 local;                 /* 0x34 */
} MobyMover;

extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *dst, const MATRIX4 *src, int hint);
extern void MatrixMul__FP8MATRIX43PC7MATRIX4T1(MATRIX43 *dst, const MATRIX4 *a, const MATRIX4 *b);

void Arena_UpdateMobyMover__FP4MobyP9MobyMoverT0(Moby *moby, MobyMover *mover, Moby *parent)
{
    MATRIX4 inverse;

    mover->parent = parent;
    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, &parent->matrix, 0);
    MatrixMul__FP8MATRIX43PC7MATRIX4T1(&mover->local, &moby->matrix, &inverse);
}
