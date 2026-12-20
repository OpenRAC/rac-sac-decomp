/* IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_11C280.c (commit 3470a58cb).
 */

typedef struct {
    float x, y, z;
} Vec3;

extern int IntersectRayWithOBBInternal__FPfPC4VEC3T1fT1N41(float *res, float *pos, Vec3 *negative, float *pt, Vec3 *scaled, Vec3 *v0, Vec3 *v1, Vec3 *v2, float best);

int IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f(float *res, float *pos, float best, float scale, float *pt, Vec3 *dir, Vec3 *v0, Vec3 *v1, Vec3 *v2)
{
    Vec3 negative;
    Vec3 scaled;

    negative.x = -v0->y;
    negative.y = -v1->y;
    negative.z = -v2->y;
    scaled.x = scale * dir->x;
    scaled.y = scale * dir->y;
    scaled.z = scale * dir->z;
    return IntersectRayWithOBBInternal__FPfPC4VEC3T1fT1N41(res, pos, &negative, pt, &scaled, v0, v1, v2, best);
}
