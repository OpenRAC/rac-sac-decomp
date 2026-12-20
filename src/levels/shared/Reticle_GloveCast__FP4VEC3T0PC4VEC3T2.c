/* Reticle_GloveCast__FP4VEC3T0PC4VEC3T2 -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps a ray along a direction; on a hit reports the hit point and the normalised surface normal.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0789C8.c (LEVEL_01:0x0789C8).
 */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CollSurfaceInfo {
    float n[4];
    char pad_10[0x10];
} CollSurfaceInfo;

extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir,
    float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ float Normalize3(float *v)
{
    float len2;
    float r0;
    float inv;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 9.5367431640625e-07f) {
        return 0.0f;
    }
    r0 = sqrtf(len2);
    inv = 1.0f / r0;
    v[0] *= inv;
    v[1] *= inv;
    v[2] *= inv;
    return r0;
}

int Reticle_GloveCast__FP4VEC3T0PC4VEC3T2(VEC3 *hit, VEC3 *nrm, const VEC3 *from, const VEC3 *dir)
{
    float d[3];
    CollSurfaceInfo info;
    float t;
    float len;
    int r;

    d[0] = dir->x;
    d[1] = dir->y;
    d[2] = dir->z;
    len = Normalize3(d);
    r = MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
        &t, &info, from, (VEC3 *)d, len, 0x68, 0, 0, 0);
    if (r != 0) {
        hit->x = from->x + d[0] * t;
        hit->y = from->y + d[1] * t;
        hit->z = from->z + d[2] * t;
        nrm->x = info.n[0];
        nrm->y = info.n[1];
        nrm->z = info.n[2];
        Normalize3((float *)nrm);
        return 1;
    }
    return 0;
}
