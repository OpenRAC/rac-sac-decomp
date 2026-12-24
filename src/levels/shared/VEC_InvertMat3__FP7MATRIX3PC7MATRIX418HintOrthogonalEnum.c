/* VEC_InvertMat3__FP7MATRIX3PC7MATRIX418HintOrthogonalEnum -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts a 3x3 matrix with orthogonal rows: transposes it and scales each row by
 * the reciprocal of its squared length. The hint argument is unused.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4318HintOrthogonalEnum.c.
 */

typedef struct MATRIX3 {
    float m[9];
} MATRIX3;

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

void VEC_InvertMat3__FP7MATRIX3PC7MATRIX418HintOrthogonalEnum(MATRIX3 *out, const MATRIX4 *in, int hint)
{
    float *o = out->m;
    const float *m = in->m;
    float r0;
    float r1;
    float r2;
    float s0;
    float s1;
    float s2;
    float o0;
    float o1;
    float o2;
    float o3;
    float o4;
    float o5;
    float o6;
    float o7;
    float o8;

    r0 = m[0] * m[0] + m[1] * m[1];
    r1 = m[4] * m[4] + m[5] * m[5];
    r2 = m[8] * m[8] + m[9] * m[9];
    r0 = r0 + m[2] * m[2];
    r1 = r1 + m[6] * m[6];
    r2 = r2 + m[10] * m[10];
    s0 = 1.0f / r0;
    s1 = 1.0f / r1;
    s2 = 1.0f / r2;
    o0 = m[0] * s0;
    o1 = m[4] * s1;
    o2 = m[8] * s2;
    o3 = m[1] * s0;
    o4 = m[5] * s1;
    o5 = m[9] * s2;
    o6 = m[2] * s0;
    o7 = m[6] * s1;
    o8 = m[10] * s2;
    o[0] = o0;
    o[1] = o1;
    o[2] = o2;
    o[3] = o3;
    o[4] = o4;
    o[5] = o5;
    o[6] = o6;
    o[7] = o7;
    o[8] = o8;
}
