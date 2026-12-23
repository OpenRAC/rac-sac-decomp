/* MergeAABBWithSphere__FP4VEC3T0PC4VEC3f -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enlarges an axis-aligned box so that it contains the cube around a sphere.
 * Each minimum becomes the smaller of its old value and center minus radius,
 * and each maximum the larger of its old value and center plus radius.
 * Returns nothing.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_11B090.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern float fabsf(float x);

static __inline__ float Min(float a, float b)
{
    float difference = b - a;

    return (a + b - fabsf(difference)) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    float difference = b - a;

    return (a + b + fabsf(difference)) * 0.5f;
}

void MergeAABBWithSphere__FP4VEC3T0PC4VEC3f(Vec3 *minimum, Vec3 *maximum, const Vec3 *center, float radius)
{
    float lowX = center->x - radius;
    float lowY = center->y - radius;
    float lowZ = center->z - radius;
    float highX = center->x + radius;
    float highY = center->y + radius;
    float highZ = center->z + radius;

    lowX = Min(minimum->x, lowX);
    lowY = Min(minimum->y, lowY);
    lowZ = Min(minimum->z, lowZ);
    highX = Max(maximum->x, highX);
    highY = Max(maximum->y, highY);
    highZ = Max(maximum->z, highZ);
    minimum->x = lowX;
    minimum->y = lowY;
    minimum->z = lowZ;
    maximum->x = highX;
    maximum->y = highY;
    maximum->z = highZ;
}
