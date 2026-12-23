/* MatrixMul__FP8MATRIX43PC8MATRIX4323MatrixOpRotateAxisYEnumff -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates a matrix about the Y axis, given the cosine and sine of the angle.
 * The Y column is unchanged; the translation row is rotated here.
 * The operation enum only selects this overload.
 */

typedef struct MATRIX43 {
    float m[12];
} MATRIX43;

extern void RightMulRotateAxisYInternal__FP7MATRIX3PC7MATRIX3ff(void *out, const void *m, float c, float s);

void MatrixMul__FP8MATRIX43PC8MATRIX4323MatrixOpRotateAxisYEnumff(MATRIX43 *out, const MATRIX43 *m, int op, float c, float s)
{
    float y0, y1, y2;
    float x, y, z;

    RightMulRotateAxisYInternal__FP7MATRIX3PC7MATRIX3ff(out, m, c, s);
    y0 = m->m[1];
    y1 = m->m[4];
    y2 = m->m[7];
    y = m->m[10];
    x = m->m[9] * s + m->m[11] * c;
    z = m->m[11] * s - m->m[9] * c;
    out->m[1] = y0;
    out->m[4] = y1;
    out->m[7] = y2;
    out->m[9] = x;
    out->m[10] = y;
    out->m[11] = z;
}
