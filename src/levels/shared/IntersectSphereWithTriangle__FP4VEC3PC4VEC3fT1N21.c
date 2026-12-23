/* IntersectSphereWithTriangle__FP4VEC3PC4VEC3fT1N21 -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point of a triangle that is nearest to a position. When the
 * squared distance is below the limit, it writes that point, the weighted sum
 * of the three corners, and returns 1. Otherwise it returns 0 and writes
 * nothing.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_11E5D0.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

extern float NearestPointOnTriangle__FPfPC4VEC3N31(Vec3 *weights, const Vec3 *position, const Vec3 *a, const Vec3 *b, const Vec3 *c);

int IntersectSphereWithTriangle__FP4VEC3PC4VEC3fT1N21(Vec3 *out, const Vec3 *position, const Vec3 *a, const Vec3 *b, const Vec3 *c, float limit)
{
    Vec3 weights;

    if (NearestPointOnTriangle__FPfPC4VEC3N31(&weights, position, a, b, c) < limit) {
        float ax = a->x, ay = a->y, az = a->z;
        float bx = b->x, by = b->y, bz = b->z;
        float cx = c->x, cy = c->y, cz = c->z;

        out->x = ax * weights.x + bx * weights.y + cx * weights.z;
        out->y = ay * weights.x + by * weights.y + cy * weights.z;
        out->z = az * weights.x + bz * weights.y + cz * weights.z;
        return 1;
    }
    return 0;
}
