/* GBPillar_GetCollisionMotionBound__FP4VEC3T0PC4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the vertical line, from just below the collision center to well above
 * it, in which the pillar moves. Returns 0 when it has no collision.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(VEC3 *center, const struct Moby *moby);

int GBPillar_GetCollisionMotionBound__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const struct Moby *moby)
{
    VEC3 center;

    if (!MOBY_GetCollisionCenter__FP4VEC3PC4Moby(&center, moby)) {
        return 0;
    }
    min->x = center.x;
    min->y = center.y - 1.0f;
    min->z = center.z;
    max->x = center.x;
    max->z = center.z;
    max->y = center.y + 20.0f;
    return 1;
}
