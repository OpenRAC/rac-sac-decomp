/* MatrixMul__FP7MATRIX4PC7MATRIX4PC7MATRIX3 -- 512 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a 4x4 matrix by a 3x3 matrix: the upper 3x3 block and the
 * translation row are transformed, the last column is set to 0, 0, 0, 1.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0EC5C0.c.
 */

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef struct MATRIX3 {
    float m[9];
} MATRIX3;

void MatrixMul__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *a, const MATRIX3 *b)
{
    float *o;
    const float *p;
    const float *q;
    float a0, a1, a2, a4, a5, a6, a8, a9, a10, a12, a13, a14;
    float b0, b1, b2, b3, b4, b5, b6, b7, b8;

    o = out->m;
    p = a->m;
    q = b->m;
    b0 = q[0];
    b1 = q[1];
    b2 = q[2];
    b3 = q[3];
    b4 = q[4];
    b5 = q[5];
    b6 = q[6];
    b7 = q[7];
    b8 = q[8];
    a0 = p[0];
    a1 = p[1];
    a2 = p[2];
    a4 = p[4];
    a5 = p[5];
    a6 = p[6];
    a8 = p[8];
    a9 = p[9];
    a10 = p[10];
    a12 = p[12];
    a13 = p[13];
    a14 = p[14];
    o[0] = a0 * b0 + a1 * b3 + a2 * b6;
    o[1] = a0 * b1 + a1 * b4 + a2 * b7;
    o[2] = a0 * b2 + a1 * b5 + a2 * b8;
    o[3] = 0;
    o[4] = a4 * b0 + a5 * b3 + a6 * b6;
    o[5] = a4 * b1 + a5 * b4 + a6 * b7;
    o[6] = a4 * b2 + a5 * b5 + a6 * b8;
    o[7] = 0;
    o[8] = a8 * b0 + a9 * b3 + a10 * b6;
    o[9] = a8 * b1 + a9 * b4 + a10 * b7;
    o[10] = a8 * b2 + a9 * b5 + a10 * b8;
    o[11] = 0;
    o[12] = a12 * b0 + a13 * b3 + a14 * b6;
    o[13] = a12 * b1 + a13 * b4 + a14 * b7;
    o[14] = a12 * b2 + a13 * b5 + a14 * b8;
    o[15] = 1.0f;
}
