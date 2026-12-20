/* MatrixMul__FP7MATRIX3PC7MATRIX323MatrixOpRotateAxisZEnumff -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a 3x3 matrix by a Z-axis rotation: the x/y parts of the three
 * rows are rotated into the destination and the z column is copied across.
 */

typedef struct {
    float x, y, z;
} Vec3;

extern void RightMulRotateAxisZInternal__FP4VEC3N20PC4VEC3N23ff(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c);

void MatrixMul__FP7MATRIX3PC7MATRIX323MatrixOpRotateAxisZEnumff(Vec3 *dst, const Vec3 *src, int op, float s, float c)
{
    float z0;
    float z1;
    float z2;

    RightMulRotateAxisZInternal__FP4VEC3N20PC4VEC3N23ff(dst, dst + 1, dst + 2, (Vec3 *)src, (Vec3 *)(src + 1), (Vec3 *)(src + 2), s, c);
    z0 = src[0].z;
    z1 = src[1].z;
    z2 = src[2].z;
    dst[0].z = z0;
    dst[1].z = z1;
    dst[2].z = z2;
}
