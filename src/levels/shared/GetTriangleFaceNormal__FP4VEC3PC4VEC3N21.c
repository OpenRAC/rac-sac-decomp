/* GetTriangleFaceNormal__FP4VEC3PC4VEC3N21 -- 800 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the unit normal of a triangle, trying each pair of edges in turn
 * until one gives a usable cross product. Returns whether one did.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ unsigned char Normalize(VEC3 *out, const VEC3 *in)
{
    float lengthSq;
    float scale;

    lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    if (lengthSq < 9.5367431640625e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return 1;
}

unsigned char GetTriangleFaceNormal__FP4VEC3PC4VEC3N21(VEC3 *normal, const VEC3 *a, const VEC3 *b, const VEC3 *c)
{
    VEC3 ab;
    VEC3 bc;
    VEC3 ca;
    VEC3 cross;

    Subtract(&ab, b, a);
    Subtract(&bc, c, b);
    Subtract(&ca, a, c);
    Cross(&cross, &ab, &bc);
    if (Normalize(normal, &cross))
        return 1;
    Cross(&cross, &bc, &ca);
    if (Normalize(normal, &cross))
        return 1;
    Cross(&cross, &ca, &ab);
    return Normalize(normal, &cross);
}
