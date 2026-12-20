/* IntersectRayWithSphereAtOrigin__FPC4VEC3T0f -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Intersects a ray with a sphere centred at the origin and returns the
 * near-side distance, or a large negative sentinel when there is no hit.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern float sqrtf(float);

float IntersectRayWithSphereAtOrigin__FPC4VEC3T0f(const VEC3 *origin, const VEC3 *dir, float radiusSq)
{
    float b = origin->x * dir->x + origin->y * dir->y + origin->z * dir->z;
    float c = origin->x * origin->x + origin->y * origin->y + origin->z * origin->z;
    float disc = b * b + radiusSq - c;

    if (disc < 0.0f) {
        return -1.0e30f;
    }
    return -sqrtf(disc) - b;
}
