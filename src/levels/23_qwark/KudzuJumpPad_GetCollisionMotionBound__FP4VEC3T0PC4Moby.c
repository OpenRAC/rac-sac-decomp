/* KudzuJumpPad_GetCollisionMotionBound__FP4VEC3T0PC4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fetches the collision center of a moby, copies it to both output vectors,
 * lowers the first one by 1.0 and returns 1.
 */

typedef struct {
    float x;
    float y;
    float z;
} V3;

extern void MOBY_GetCollisionCenter__FP4VEC3PC4Moby(V3 *out, const void *moby);

int KudzuJumpPad_GetCollisionMotionBound__FP4VEC3T0PC4Moby(V3 *first, V3 *second, const void *moby)
{
    V3 center;

    MOBY_GetCollisionCenter__FP4VEC3PC4Moby(&center, moby);
    first->x = center.x;
    first->y = center.y;
    first->z = center.z;
    second->x = center.x;
    second->y = center.y;
    second->z = center.z;
    first->y = first->y - 1.0f;
    return 1;
}
