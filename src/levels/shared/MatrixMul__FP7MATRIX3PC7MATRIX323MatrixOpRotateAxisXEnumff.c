/* MatrixMul__FP7MATRIX3PC7MATRIX323MatrixOpRotateAxisXEnumff -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a 3x3 matrix by an X-axis rotation: the y/z parts of the three
 * rows are rotated into the destination and the x column is copied across.
 */

typedef struct {
    float x, y, z;
} Vec3;

extern void RightMulRotateAxisXInternal__FP4VEC3N20PC4VEC3N23ff(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c);

void MatrixMul__FP7MATRIX3PC7MATRIX323MatrixOpRotateAxisXEnumff(Vec3 *dst, const Vec3 *src, int op, float s, float c)
{
    float x2;
    float x0;
    float x1;

    RightMulRotateAxisXInternal__FP4VEC3N20PC4VEC3N23ff(dst, dst + 1, dst + 2, (Vec3 *)src, (Vec3 *)(src + 1), (Vec3 *)(src + 2), s, c);
    x0 = src[0].x;
    x1 = src[1].x;
    x2 = src[2].x;
    dst[0].x = x0;
    dst[1].x = x1;
    dst[2].x = x2;
}
