/* MatrixMul__FP8MATRIX43PC7MATRIX423MatrixOpRotateAxisZEnumff -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a matrix by a Z-axis rotation: the x/y parts of the three axes
 * and of the translation are rotated and the z column is copied across.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MatrixMul__FP7MATRIX3PC7MATRIX323MatrixOpRotateAxisZEnumff.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

extern void RightMulRotateAxisZInternal__FP4VEC3N20PC4VEC3N23ff(Vec3 *o0, Vec3 *o1, Vec3 *o2, const Vec3 *i0, const Vec3 *i1, const Vec3 *i2, float s, float c);

void MatrixMul__FP8MATRIX43PC7MATRIX423MatrixOpRotateAxisZEnumff(MATRIX43 *out, const MATRIX4 *m, int op, float s, float c)
{
    float x;
    float y;
    float z0;
    float z1;
    float z2;
    float z3;

    RightMulRotateAxisZInternal__FP4VEC3N20PC4VEC3N23ff((Vec3 *)out->m[0], (Vec3 *)out->m[1], (Vec3 *)out->m[2],
                                                        (const Vec3 *)m->m[0], (const Vec3 *)m->m[1], (const Vec3 *)m->m[2], s, c);
    z0 = m->m[0][2];
    z1 = m->m[1][2];
    z2 = m->m[2][2];
    x = m->m[3][0];
    y = m->m[3][1];
    z3 = m->m[3][2];
    out->m[0][2] = z0;
    out->m[1][2] = z1;
    out->m[2][2] = z2;
    out->m[3][0] = x * c - y * s;
    out->m[3][1] = x * s + y * c;
    out->m[3][2] = z3;
}
