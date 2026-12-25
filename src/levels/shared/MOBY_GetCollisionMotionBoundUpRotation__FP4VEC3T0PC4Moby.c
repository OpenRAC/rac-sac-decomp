/* MOBY_GetCollisionMotionBoundUpRotation__FP4VEC3T0PC4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the bounds that the moby sweeps while turning about its up axis to its collision
 * center. Returns whether both the bounds and the center exist.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern int MOBY_GetCollisionAABBLocalUpRotating__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(VEC3 *center, const Moby *moby);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int MOBY_GetCollisionMotionBoundUpRotation__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby)
{
    VEC3 center;

    if (MOBY_GetCollisionAABBLocalUpRotating__FP4VEC3T0PC4Moby(min, max, moby)
        && MOBY_GetCollisionCenter__FP4VEC3PC4Moby(&center, moby)) {
        Add(min, min, &center);
        Add(max, max, &center);
        return 1;
    }
    return 0;
}
