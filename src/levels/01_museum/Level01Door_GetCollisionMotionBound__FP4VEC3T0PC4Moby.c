/* Level01Door_GetCollisionMotionBound__FP4VEC3T0PC4Moby -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the bounds of the door's collision center swept three units along the
 * door's first axis, or 0 when the door has no collision center.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC3 axis;                      /* 0x00 */
} Moby;

extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(VEC3 *out, const Moby *moby);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

int Level01Door_GetCollisionMotionBound__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *self)
{
    VEC3 center;
    VEC3 end;

    if (!MOBY_GetCollisionCenter__FP4VEC3PC4Moby(&center, self)) {
        return 0;
    }
    end.x = center.x + self->axis.x * 3.0f;
    end.y = center.y + self->axis.y * 3.0f;
    end.z = center.z + self->axis.z * 3.0f;
    min->x = *Min(&center.x, &end.x);
    min->y = *Min(&center.y, &end.y);
    min->z = *Min(&center.z, &end.z);
    max->x = *Max(&center.x, &end.x);
    max->y = *Max(&center.y, &end.y);
    max->z = *Max(&center.z, &end.z);
    return 1;
}
