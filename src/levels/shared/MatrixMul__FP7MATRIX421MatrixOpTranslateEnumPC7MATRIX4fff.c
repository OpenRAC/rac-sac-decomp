/* MatrixMul__FP7MATRIX421MatrixOpTranslateEnumPC7MATRIX4fff -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a translated copy of a 4x4 matrix: the rotation part is copied and the
 * translation row is transformed by the offset.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_128A88.c (commit 3470a58cb).
 */

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef enum MatrixOpTranslateEnum {
    MatrixOpTranslate
} MatrixOpTranslateEnum;

void MatrixMul__FP7MATRIX421MatrixOpTranslateEnumPC7MATRIX4fff(MATRIX4 *out, MatrixOpTranslateEnum op, const MATRIX4 *matrix, float x, float y, float z)
{
    float m0 = matrix->m[0];
    float m1 = matrix->m[1];
    float m2 = matrix->m[2];
    float m4 = matrix->m[4];
    float m5 = matrix->m[5];
    float m6 = matrix->m[6];
    float m8 = matrix->m[8];
    float m9 = matrix->m[9];
    float m10 = matrix->m[10];
    float m12 = matrix->m[12];
    float m13 = matrix->m[13];
    float m14 = matrix->m[14];
    float t0 = x * m0 + y * m4 + z * m8 + m12;
    float t1 = x * m1 + y * m5 + z * m9 + m13;
    float t2 = x * m2 + y * m6 + z * m10 + m14;
    out->m[15] = 1.0f;
    out->m[0] = m0;
    out->m[1] = m1;
    out->m[2] = m2;
    out->m[4] = m4;
    out->m[5] = m5;
    out->m[6] = m6;
    out->m[8] = m8;
    out->m[9] = m9;
    out->m[10] = m10;
    out->m[12] = t0;
    out->m[13] = t1;
    out->m[14] = t2;
    out->m[7] = 0;
    out->m[11] = 0;
    out->m[3] = 0;
}
