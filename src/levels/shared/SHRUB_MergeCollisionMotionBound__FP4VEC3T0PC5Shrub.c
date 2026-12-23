/* SHRUB_MergeCollisionMotionBound__FP4VEC3T0PC5Shrub -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Grows a bounding box so that it also holds the collision box of a shrub.
 * Leaves the box alone when the shrub has no collision.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Shrub;

extern int SHRUB_GetCollisionAABB__FP4VEC3T0PC5Shrub(VEC3 *min, VEC3 *max,
    const struct Shrub *shrub);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b > *a ? b : a;
}

/* Grows a box so that it also holds another box. */
static __inline__ void MergeBox(VEC3 *min, VEC3 *max, const VEC3 *boxMin, const VEC3 *boxMax)
{
    min->x = *Min(&boxMin->x, &min->x);
    min->y = *Min(&boxMin->y, &min->y);
    min->z = *Min(&boxMin->z, &min->z);
    max->x = *Max(&boxMax->x, &max->x);
    max->y = *Max(&boxMax->y, &max->y);
    max->z = *Max(&boxMax->z, &max->z);
}

void SHRUB_MergeCollisionMotionBound__FP4VEC3T0PC5Shrub(VEC3 *min, VEC3 *max,
    const struct Shrub *shrub)
{
    VEC3 boxMin;
    VEC3 boxMax;

    if (SHRUB_GetCollisionAABB__FP4VEC3T0PC5Shrub(&boxMin, &boxMax, shrub)) {
        MergeBox(min, max, &boxMin, &boxMax);
    }
}
