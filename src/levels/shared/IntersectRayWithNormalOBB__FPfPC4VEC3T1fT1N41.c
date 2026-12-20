/* IntersectRayWithNormalOBB__FPfPC4VEC3T1fT1N41 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_11BFC8.c (commit 3470a58cb).
 */

extern int IntersectRayWithOBBInternal__FPfPC4VEC3T1fT1N41(float *out, const float *center, const float *direction,
                       const float *origin, const float *extent, const float *axis_x,
                       const float *axis_y, const float *axis_z, float limit);

int IntersectRayWithNormalOBB__FPfPC4VEC3T1fT1N41(float *out, const float *center, const float *direction,
                const float *origin, const float *extent, const float *axis_x,
                const float *axis_y, const float *axis_z, float limit)
{
    float projected[3];
    projected[0] = direction[0] * axis_x[0] + direction[1] * axis_x[1] + direction[2] * axis_x[2];
    projected[1] = direction[0] * axis_y[0] + direction[1] * axis_y[1] + direction[2] * axis_y[2];
    projected[2] = direction[0] * axis_z[0] + direction[1] * axis_z[1] + direction[2] * axis_z[2];
    return IntersectRayWithOBBInternal__FPfPC4VEC3T1fT1N41(out, center, projected, origin, extent, axis_x, axis_y, axis_z, limit);
}
