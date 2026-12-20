/* RightMulRotateAxisYInternal__FP7MATRIX4PC7MATRIX4ff -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Right-multiplies a 4x4 matrix by a rotation about the Y axis given as a
 * cosine and sine; the middle column is left unchanged.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_13A840.c.
 */

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

void RightMulRotateAxisYInternal__FP7MATRIX4PC7MATRIX4ff(MATRIX4 *out, const MATRIX4 *m, float c, float s)
{
    float m0 = m->m[0];
    float m2 = m->m[2];
    float m4 = m->m[4];
    float m6 = m->m[6];
    float m8 = m->m[8];
    float m10 = m->m[10];

    out->m[0] = m0 * s + m2 * c;
    out->m[2] = m2 * s - m0 * c;
    out->m[4] = m4 * s + m6 * c;
    out->m[6] = m6 * s - m4 * c;
    out->m[8] = m8 * s + m10 * c;
    out->m[10] = m10 * s - m8 * c;
}
