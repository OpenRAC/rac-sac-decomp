/* MatrixMul__FP8MATRIX43PC7MATRIX423MatrixOpRotateAxisXEnumff -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a matrix by an X-axis rotation of a given sine and cosine: the
 * y/z parts of the axes and of the translation turn, the x column is copied.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

extern void RightMulRotateAxisXInternal__FP4VEC3N20PC4VEC3N23ff(VEC3 *o0, VEC3 *o1, VEC3 *o2, const VEC3 *i0, const VEC3 *i1, const VEC3 *i2, float s, float c);

void MatrixMul__FP8MATRIX43PC7MATRIX423MatrixOpRotateAxisXEnumff(MATRIX43 *out, const MATRIX4 *m, int op, float s, float c)
{
    float x0;
    float x1;
    float x2;
    float x3;
    float y;
    float z;

    RightMulRotateAxisXInternal__FP4VEC3N20PC4VEC3N23ff(&out->row[0], &out->row[1], &out->row[2], (const VEC3 *)&m->row[0], (const VEC3 *)&m->row[1], (const VEC3 *)&m->row[2], s, c);
    x0 = m->row[0].x;
    x1 = m->row[1].x;
    x2 = m->row[2].x;
    x3 = m->row[3].x;
    y = m->row[3].y * c - m->row[3].z * s;
    z = m->row[3].y * s + m->row[3].z * c;
    out->row[0].x = x0;
    out->row[1].x = x1;
    out->row[2].x = x2;
    out->row[3].x = x3;
    out->row[3].y = y;
    out->row[3].z = z;
}
