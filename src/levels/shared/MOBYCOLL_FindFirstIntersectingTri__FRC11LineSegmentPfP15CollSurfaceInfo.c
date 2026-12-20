/* MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a probe along the segment between two points and reports the scaled hit distance.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0214B8.c.
 */

extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *hit, void *info, float *origin, float *dir, float len, int a4, int a5, int a6, unsigned int a7);

static __inline__ void sub3_0214B8(float *o, float *a, float *b)
{
    o[0] = a[0] - b[0];
    o[1] = a[1] - b[1];
    o[2] = a[2] - b[2];
}

int MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(float *seg, float *out, void *info)
{
    float d[3];
    float n[3];
    float tmp[8];
    float hit[4];
    float len2;
    float len;
    float inv;

    sub3_0214B8(d, seg + 3, seg);
    len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (len2 < 1.00000011e-06f) {
        return 0;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    n[0] = inv * d[0];
    n[1] = inv * d[1];
    n[2] = inv * d[2];
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(hit, info != 0 ? info : tmp, seg, n, len, 0x28, 0, 0, 0) == 0) {
        return 0;
    }
    if (out != 0) {
        *out = hit[0] * inv;
    }
    return 1;
}
