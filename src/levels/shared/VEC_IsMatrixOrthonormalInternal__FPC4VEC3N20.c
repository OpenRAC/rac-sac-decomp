/* VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20 -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests whether three vectors form an orthonormal set: each has unit length
 * and each pair is close to perpendicular.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern float fabsf(float x);

static __inline__ int IsUnitLength(const VEC3 *v)
{
    return fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 0.03f;
}

static __inline__ int IsPerpendicular(const VEC3 *a, const VEC3 *b)
{
    return fabsf(a->x * b->x + a->y * b->y + a->z * b->z) <= 0.07f;
}

int VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(const VEC3 *a, const VEC3 *b, const VEC3 *c)
{
    unsigned char ok;

    ok = IsUnitLength(a);
    if (!ok) {
        return 0;
    }
    ok = IsUnitLength(b);
    if (!ok) {
        return 0;
    }
    ok = IsUnitLength(c);
    if (!ok) {
        return 0;
    }
    ok = IsPerpendicular(a, b);
    if (!ok) {
        return 0;
    }
    ok = IsPerpendicular(a, c);
    if (!ok) {
        return 0;
    }
    ok = IsPerpendicular(b, c);
    if (!ok) {
        return 0;
    }
    return 1;
}
