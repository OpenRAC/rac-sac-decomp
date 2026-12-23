/* NearestPointOnSegmentODEToPoint__FPC4VEC3N20f -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Projects a point on a line given by its origin and direction and returns the
 * distance along the line, clamped to the range -radius to radius.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern float fabsf(float);

float NearestPointOnSegmentODEToPoint__FPC4VEC3N20f(const VEC3 *point, const VEC3 *origin,
                                                    const VEC3 *dir, float radius)
{
    float x = origin->x;
    float y = origin->y;
    float z = origin->z;
    float dot = dir->x * (point->x - x) + dir->y * (point->y - y) + dir->z * (point->z - z);
    float twice = radius + radius;
    float a = dot - radius + fabsf(radius + dot);

    return (a + twice - fabsf(twice - a)) * 0.25f;
}

