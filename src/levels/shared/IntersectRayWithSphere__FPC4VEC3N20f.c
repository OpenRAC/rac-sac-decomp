/* IntersectRayWithSphere__FPC4VEC3N20f -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the distance along a ray, given by its origin and its unit direction, at
 * which it enters a sphere given by its centre and squared radius, or -1e30 when
 * the ray's line misses the sphere.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

float IntersectRayWithSphere__FPC4VEC3N20f(const VEC3 *origin, const VEC3 *dir, const VEC3 *center, float radiusSquared)
{
    float originX = origin->x;
    float originY = origin->y;
    float originZ = origin->z;
    float x = originX - center->x;
    float y = originY - center->y;
    float z = originZ - center->z;
    float b = dir->x * x + dir->y * y + dir->z * z;
    float disc = b * b + radiusSquared - (x * x + y * y + z * z);

    if (disc < 0.0f)
        return -1e30f;
    return -Sqrt(disc) - b;
}
