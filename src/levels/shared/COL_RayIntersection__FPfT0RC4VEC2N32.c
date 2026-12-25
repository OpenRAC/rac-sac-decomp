/* COL_RayIntersection__FPfT0RC4VEC2N32 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Intersects two rays in the plane, each given by a start point and a direction,
 * and stores where the crossing lies along each of them, in multiples of its
 * direction vector.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

static __inline__ float Cross(const VEC2 *a, const VEC2 *b)
{
    return a->y * b->x - a->x * b->y;
}

void COL_RayIntersection__FPfT0RC4VEC2N32(float *t0, float *t1, const VEC2 *p0, const VEC2 *d0,
                                          const VEC2 *p1, const VEC2 *d1)
{
    VEC2 d;

    d.x = p1->x - p0->x;
    d.y = p1->y - p0->y;
    *t0 = Cross(&d, d1) / Cross(d0, d1);

    d.x = -d.x;
    d.y = -d.y;
    *t1 = Cross(&d, d0) / Cross(d1, d0);
}
