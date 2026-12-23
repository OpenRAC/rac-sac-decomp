/* MatrixMul__FP7MATRIX4PC7MATRIX423MatrixOpRotateAxisXEnumff -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Right-multiplies a 4x4 matrix by a rotation about the X axis given as a
 * sine and cosine pair. The op argument is not read.
 */

typedef struct {
    float m[4][4];
} Mat4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern void RightMulRotateAxisXInternal__FP4VEC3N20PC4VEC3N23ff(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c);

void MatrixMul__FP7MATRIX4PC7MATRIX423MatrixOpRotateAxisXEnumff(Mat4 *out, Mat4 *in, int op, float s, float c)
{
    float x0, x1, x2, x3, y, z;

    RightMulRotateAxisXInternal__FP4VEC3N20PC4VEC3N23ff((Vec3 *)out->m[0], (Vec3 *)out->m[1], (Vec3 *)out->m[2],
                                                        (Vec3 *)in->m[0], (Vec3 *)in->m[1], (Vec3 *)in->m[2], s, c);
    x0 = in->m[0][0];
    x1 = in->m[1][0];
    x2 = in->m[2][0];
    x3 = in->m[3][0];
    y = in->m[3][1];
    z = in->m[3][2];
    out->m[0][0] = x0;
    out->m[1][0] = x1;
    out->m[2][0] = x2;
    out->m[3][0] = x3;
    out->m[3][1] = y * c - z * s;
    out->m[3][2] = y * s + z * c;
}
