/* VEC_InvertMat3__FP8MATRIX43PC8MATRIX4318HintOrthogonalEnum -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts the 3x3 part of a 4x3 transform: it is transposed and each row is
 * scaled by the reciprocal of its own squared length. The hint argument is
 * unused.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4318HintOrthogonalEnum.c.
 */

typedef struct MATRIX43 {
    float m[12];
} MATRIX43;

void VEC_InvertMat3__FP8MATRIX43PC8MATRIX4318HintOrthogonalEnum(MATRIX43 *out, const MATRIX43 *in, int hint)
{
    float *o = out->m;
    const float *m = in->m;
    float s0, s1, s2;
    float o0, o1, o2;
    float o3, o4, o5;
    float o6, o7, o8;
    float r0, r1, r2;

    r0 = m[0] * m[0] + m[1] * m[1];
    r1 = m[3] * m[3] + m[4] * m[4];
    r2 = m[6] * m[6] + m[7] * m[7];
    r0 = r0 + m[2] * m[2];
    r1 = r1 + m[5] * m[5];
    r2 = r2 + m[8] * m[8];
    s0 = 1.0f / r0;
    s1 = 1.0f / r1;
    s2 = 1.0f / r2;
    o0 = m[0] * s0;
    o1 = m[3] * s1;
    o2 = m[6] * s2;
    o3 = m[1] * s0;
    o4 = m[4] * s1;
    o5 = m[7] * s2;
    o6 = m[2] * s0;
    o7 = m[5] * s1;
    o8 = m[8] * s2;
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
