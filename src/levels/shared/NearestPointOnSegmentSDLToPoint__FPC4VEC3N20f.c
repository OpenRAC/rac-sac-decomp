/* NearestPointOnSegmentSDLToPoint__FPC4VEC3N20f -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the distance along a segment, from its start, of the point nearest to
 * a query point: the projection onto the unit direction, clamped to the length.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern float fabsf(float x);

static __inline__ float DotDifference(const VEC3 *dir, const VEC3 *a, const VEC3 *b)
{
    float ax = a->x, ay = a->y, az = a->z;
    float bx = b->x, by = b->y, bz = b->z;

    return dir->x * (ax - bx) + dir->y * (ay - by) + dir->z * (az - bz);
}

float NearestPointOnSegmentSDLToPoint__FPC4VEC3N20f(const VEC3 *point, const VEC3 *start, const VEC3 *dir, float length)
{
    float t = DotDifference(dir, point, start);
    float twice = t + fabsf(t);
    float limit = length + length;

    return (twice + limit - fabsf(limit - twice)) * 0.25f;
}
