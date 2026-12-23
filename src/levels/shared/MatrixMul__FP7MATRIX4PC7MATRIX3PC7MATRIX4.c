/* MatrixMul__FP7MATRIX4PC7MATRIX3PC7MATRIX4 -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a 3x3 matrix by a 4x4 matrix: the upper 3x3 block is the product,
 * the translation row is copied and the last column is set to 0, 0, 0, 1.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MatrixMul__FP7MATRIX4PC7MATRIX4PC7MATRIX3.c.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct MATRIX3 {
    float m[3][3];
} MATRIX3;

void MatrixMul__FP7MATRIX4PC7MATRIX3PC7MATRIX4(MATRIX4 *out, const MATRIX3 *a, const MATRIX4 *b)
{
    float a00 = a->m[0][0];
    float a01 = a->m[0][1];
    float a02 = a->m[0][2];
    float a10 = a->m[1][0];
    float a11 = a->m[1][1];
    float a12 = a->m[1][2];
    float a20 = a->m[2][0];
    float a21 = a->m[2][1];
    float a22 = a->m[2][2];
    float b00 = b->m[0][0];
    float b01 = b->m[0][1];
    float b02 = b->m[0][2];
    float b10 = b->m[1][0];
    float b11 = b->m[1][1];
    float b12 = b->m[1][2];
    float b20 = b->m[2][0];
    float b21 = b->m[2][1];
    float b22 = b->m[2][2];
    float b30 = b->m[3][0];
    float b31 = b->m[3][1];
    float b32 = b->m[3][2];

    out->m[0][0] = a00 * b00 + a01 * b10 + a02 * b20;
    out->m[0][1] = a00 * b01 + a01 * b11 + a02 * b21;
    out->m[0][2] = a00 * b02 + a01 * b12 + a02 * b22;
    out->m[0][3] = 0.0f;
    out->m[1][0] = a10 * b00 + a11 * b10 + a12 * b20;
    out->m[1][1] = a10 * b01 + a11 * b11 + a12 * b21;
    out->m[1][2] = a10 * b02 + a11 * b12 + a12 * b22;
    out->m[1][3] = 0.0f;
    out->m[2][0] = a20 * b00 + a21 * b10 + a22 * b20;
    out->m[2][1] = a20 * b01 + a21 * b11 + a22 * b21;
    out->m[2][2] = a20 * b02 + a21 * b12 + a22 * b22;
    out->m[2][3] = 0.0f;
    out->m[3][0] = b30;
    out->m[3][1] = b31;
    out->m[3][2] = b32;
    out->m[3][3] = 1.0f;
}
