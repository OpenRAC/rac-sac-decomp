/* MatrixMul__FP7MATRIX4PC7MATRIX423MatrixOpRotateAxisYEnumff -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates a matrix about the Y axis, given the cosine and sine of the angle.
 * The Y column is unchanged; the translation row is rotated here.
 * The operation enum only selects this overload.
 */

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

extern void RightMulRotateAxisYInternal__FP7MATRIX4PC7MATRIX4ff(MATRIX4 *out, const MATRIX4 *m, float c, float s);

void MatrixMul__FP7MATRIX4PC7MATRIX423MatrixOpRotateAxisYEnumff(MATRIX4 *out, const MATRIX4 *m, int op, float c, float s)
{
    float y0, y1, y2;
    float x, y, z;

    RightMulRotateAxisYInternal__FP7MATRIX4PC7MATRIX4ff(out, m, c, s);
    y0 = m->m[1];
    y1 = m->m[5];
    y2 = m->m[9];
    y = m->m[13];
    x = m->m[12] * s + m->m[14] * c;
    z = m->m[14] * s - m->m[12] * c;
    out->m[1] = y0;
    out->m[5] = y1;
    out->m[9] = y2;
    out->m[12] = x;
    out->m[13] = y;
    out->m[14] = z;
}
