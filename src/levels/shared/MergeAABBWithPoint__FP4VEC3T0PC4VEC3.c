/* MergeAABBWithPoint__FP4VEC3T0PC4VEC3 -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Grows a bounding box, given by its two corners, so that it holds a point.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

static __inline__ float Min(float a, float b)
{
    float d = __builtin_fabsf(b - a);

    return (a + b - d) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    float d = __builtin_fabsf(b - a);

    return (a + b + d) * 0.5f;
}

void MergeAABBWithPoint__FP4VEC3T0PC4VEC3(VEC3 *min, VEC3 *max, const VEC3 *point)
{
    float x = point->x;
    float y = point->y;
    float z = point->z;
    float minX = Min(min->x, x);
    float minY = Min(min->y, y);
    float minZ = Min(min->z, z);
    float maxX = Max(max->x, x);
    float maxY = Max(max->y, y);
    float maxZ = Max(max->z, z);

    min->x = minX;
    min->y = minY;
    min->z = minZ;
    max->x = maxX;
    max->y = maxY;
    max->z = maxZ;
}
