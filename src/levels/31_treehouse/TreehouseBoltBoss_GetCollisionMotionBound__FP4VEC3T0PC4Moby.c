/* TreehouseBoltBoss_GetCollisionMotionBound__FP4VEC3T0PC4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fetches the collision center of a moby into the first vector and, when
 * the lookup succeeds, copies that vector to the second. Returns the
 * success flag.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1C6480.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} V3;

extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(V3 *a0, const void *a1);

int TreehouseBoltBoss_GetCollisionMotionBound__FP4VEC3T0PC4Moby(V3 *src, V3 *dst, const void *moby)
{
    int ok;

    ok = MOBY_GetCollisionCenter__FP4VEC3PC4Moby(src, moby) != 0;
    if (ok) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    return ok;
}
