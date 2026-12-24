/* TIE_GetCollisionMotionBound__FP4VEC3T0PC3Tie -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The motion bound of a tie is its collision box. Returns 0 when it has none.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_0036D8.c.
 */

struct VEC3;
struct Tie;

extern int TIE_GetCollisionAABB__FP4VEC3T0PC3Tie(struct VEC3 *min, struct VEC3 *max, const struct Tie *tie);

int TIE_GetCollisionMotionBound__FP4VEC3T0PC3Tie(struct VEC3 *min, struct VEC3 *max, const struct Tie *tie)
{
    return TIE_GetCollisionAABB__FP4VEC3T0PC3Tie(min, max, tie);
}
