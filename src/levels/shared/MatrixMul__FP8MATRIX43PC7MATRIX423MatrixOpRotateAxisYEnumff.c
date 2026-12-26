/* MatrixMul__FP8MATRIX43PC7MATRIX423MatrixOpRotateAxisYEnumff -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a 4x4 matrix by a rotation around the Y axis, given by its cosine and
 * sine, into a 4x3 matrix.
 */

extern void func_FE_061198(float *out, const float *m, float c, float s);

void MatrixMul__FP8MATRIX43PC7MATRIX423MatrixOpRotateAxisYEnumff(float *out, const float *m, int op, float c, float s)
{
    float y0;
    float y1;
    float y2;
    float x;
    float y;
    float z;

    func_FE_061198(out, m, c, s);
    y0 = m[1];
    y1 = m[5];
    y2 = m[9];
    y = m[13];
    x = m[12] * s + m[14] * c;
    z = m[14] * s - m[12] * c;
    out[1] = y0;
    out[4] = y1;
    out[7] = y2;
    out[9] = x;
    out[10] = y;
    out[11] = z;
}
