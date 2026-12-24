/* SHRUB_GetCollisionMotionBound__FP4VEC3T0PC5Shrub -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the bounding box of the shrub as its motion bound. Returns nonzero
 * when there is one.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_0036D8.c.
 */

struct VEC3;
struct Shrub;

extern int SHRUB_GetCollisionAABB__FP4VEC3T0PC5Shrub(struct VEC3 *min, struct VEC3 *max, const struct Shrub *shrub);

int SHRUB_GetCollisionMotionBound__FP4VEC3T0PC5Shrub(struct VEC3 *min, struct VEC3 *max, const struct Shrub *shrub)
{
    return SHRUB_GetCollisionAABB__FP4VEC3T0PC5Shrub(min, max, shrub);
}
