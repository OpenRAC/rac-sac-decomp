/* HenchbotGondola_LandOnGondola__FP4MobyT0 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a henchbot on the floor of a gondola, and keeps the matrix of the gondola and the
 * matrix of the henchbot relative to it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct Moby Moby;

typedef struct HenchbotState {
    char pad_00[0x94];
    Moby *gondola;                  /* 0x94 */
    MATRIX43 gondolaMatrix;         /* 0x98 */
    MATRIX43 localMatrix;           /* 0xC8 */
} HenchbotState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    HenchbotState *state;           /* 0x58 */
};

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const MATRIX4 *in, int hint);
extern void MatrixMul__FP8MATRIX43PC7MATRIX4T1(MATRIX43 *out, const MATRIX4 *a, const MATRIX4 *b);

void HenchbotGondola_LandOnGondola__FP4MobyT0(Moby *moby, Moby *gondola)
{
    HenchbotState *state = moby->state;
    MATRIX4 inverse;

    state->gondola = gondola;
    GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.pos, 1.0f, 0, 1);
    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&state->gondolaMatrix, &state->gondola->matrix);
    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, &state->gondola->matrix, 0);
    MatrixMul__FP8MATRIX43PC7MATRIX4T1(&state->localMatrix, &moby->matrix, &inverse);
}
