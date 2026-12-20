/* VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX418HintOrthogonalEnum -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts a 4x3 transform (3x4 output layout): the 3x3 part is transposed,
 * each row is scaled by the reciprocal of its own squared length, and the
 * translation is rotated back and negated. The hint argument is unused.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_126A00.c.
 */

typedef struct MATRIX43 {
    float m[12];
} MATRIX43;

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX418HintOrthogonalEnum(MATRIX43 *out, const MATRIX4 *in, int hint)
{
    float *o = out->m;
    const float *m = in->m;
    float s0;
    float s1;
    float s2;
    float o0;
    float o1;
    float o2;
    float o4;
    float o5;
    float o6;
    float o8;
    float o9;
    float o10;
    float t0;
    float t1;
    float t2;

    float r0;
    float r1;
    float r2;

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
    o4 = m[1] * s0;
    o5 = m[5] * s1;
    o6 = m[9] * s2;
    o8 = m[2] * s0;
    o9 = m[6] * s1;
    o10 = m[10] * s2;
    o[0] = o0;
    o[1] = o1;
    o[2] = o2;
    o[3] = o4;
    o[4] = o5;
    o[5] = o6;
    o[6] = o8;
    o[7] = o9;
    o[8] = o10;
    t0 = m[12];
    t1 = m[13];
    t2 = m[14];
    o[9] = (-o0 * t0 - o4 * t1) - o8 * t2;
    o[10] = (-o1 * t0 - o5 * t1) - o9 * t2;
    o[11] = (-o2 * t0 - o6 * t1) - o10 * t2;
}
