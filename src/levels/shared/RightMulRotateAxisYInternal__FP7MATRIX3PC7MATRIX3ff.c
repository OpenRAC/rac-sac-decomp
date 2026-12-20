/* RightMulRotateAxisYInternal__FP7MATRIX3PC7MATRIX3ff -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Right-multiplies a 3x3 matrix by a rotation about the Y axis given as a
 * cosine and sine; the middle column is left unchanged.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_13A840.c.
 */

typedef struct MATRIX3 {
    float m[9];
} MATRIX3;

void RightMulRotateAxisYInternal__FP7MATRIX3PC7MATRIX3ff(MATRIX3 *out, const MATRIX3 *m, float c, float s)
{
    float m0 = m->m[0];
    float m2 = m->m[2];
    float m3 = m->m[3];
    float m5 = m->m[5];
    float m6 = m->m[6];
    float m8 = m->m[8];

    out->m[0] = m0 * s + m2 * c;
    out->m[2] = m2 * s - m0 * c;
    out->m[3] = m3 * s + m5 * c;
    out->m[5] = m5 * s - m3 * c;
    out->m[6] = m6 * s + m8 * c;
    out->m[8] = m8 * s - m6 * c;
}
