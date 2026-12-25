/* VEC_MakeTranslateMat__FP7MATRIX4PC4VEC3 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a matrix that only translates by the given vector.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

static __inline__ void SetVec4(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void SetMat4(MATRIX4 *m, float xx, float xy, float xz, float xw, float yx, float yy, float yz, float yw,
    float zx, float zy, float zz, float zw, float wx, float wy, float wz, float ww)
{
    SetVec4(&m->row[0], xx, xy, xz, xw);
    SetVec4(&m->row[1], yx, yy, yz, yw);
    SetVec4(&m->row[2], zx, zy, zz, zw);
    SetVec4(&m->row[3], wx, wy, wz, ww);
}

void VEC_MakeTranslateMat__FP7MATRIX4PC4VEC3(MATRIX4 *m, const VEC3 *t)
{
    SetMat4(m, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, t->x, t->y, t->z, 1.0f);
}
