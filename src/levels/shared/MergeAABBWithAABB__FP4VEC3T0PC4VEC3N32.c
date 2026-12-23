/* MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32 -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the axis-aligned box that contains two boxes given by their lowest
 * and highest corners. The lower corner takes the smaller coordinate of both
 * boxes on each axis and the upper corner the larger one. All six results are
 * computed before they are stored, so an output may be one of the inputs.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_11AFC0.c.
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

void MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(Vec3 *low, Vec3 *high, const Vec3 *low_a, const Vec3 *high_a, const Vec3 *low_b, const Vec3 *high_b)
{
    float low_x = Min(low_a->x, low_b->x);
    float low_y = Min(low_a->y, low_b->y);
    float low_z = Min(low_a->z, low_b->z);
    float high_x = Max(high_a->x, high_b->x);
    float high_y = Max(high_a->y, high_b->y);
    float high_z = Max(high_a->z, high_b->z);

    low->x = low_x;
    low->y = low_y;
    low->z = low_z;
    high->x = high_x;
    high->y = high_y;
    high->z = high_z;
}
