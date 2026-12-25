/* ShardGun_CheckLOS__FP4MobyPC4VEC3T1f -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the line from the given origin is free: it hits nothing, or the
 * first thing it hits is the given moby.
 */

struct Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    int unk_0C;
    struct Moby *moby;          /* 0x10 */
    int type;                   /* 0x14 */
    int unk_18[2];
} CollSurfaceInfo;

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir,
    float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ int IsMobyHit(const CollSurfaceInfo *info)
{
    return info->type == 2;
}

int ShardGun_CheckLOS__FP4MobyPC4VEC3T1f(struct Moby *moby, const VEC3 *origin, const VEC3 *dir,
                                         float length)
{
    CollSurfaceInfo info;
    float distance = 0.0f;

    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, &info, origin, dir, length, 0x868, 0, 0, 0)) {
        if (!IsMobyHit(&info))
            return 0;
        if (info.moby != moby)
            return 0;
    }
    return 1;
}
