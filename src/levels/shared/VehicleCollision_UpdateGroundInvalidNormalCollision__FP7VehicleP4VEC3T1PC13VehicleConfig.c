/* VehicleCollision_UpdateGroundInvalidNormalCollision__FP7VehicleP4VEC3T1PC13VehicleConfig -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for ground below a vehicle whose ground normal is not usable. When it is
 * near enough, puts the position at ride height above it, returns the normal of
 * the ground and answers 1. The new height is also stored in the local start point
 * of the ray, which is not read again; the retail code does this store too.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Vehicle;

typedef struct VehicleConfig {
    char pad_00[0x28];
    float rideHeight;                       /* 0x28 */
    float rayHeight;                        /* 0x2C */
    float reach;                            /* 0x30 */
} VehicleConfig;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    unsigned char flags;                    /* 0x0C */
    void *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

extern const float D_L08_0024E844;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *from, float bottom, int mask, int flags);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

int VehicleCollision_UpdateGroundInvalidNormalCollision__FP7VehicleP4VEC3T1PC13VehicleConfig(struct Vehicle *self, VEC3 *pos, VEC3 *normal, const VehicleConfig *config)
{
    VEC3 from;
    CollSurfaceInfo info;
    float distance;
    float height = config->rayHeight;

    from.x = pos->x;
    from.y = pos->y + height;
    from.z = pos->z;
    if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, &from, from.y - D_L08_0024E844, 0x38, 0)
        && distance <= config->reach + height) {
        from.y += config->rideHeight - distance;
        Vec3Copy(pos, &from);
        Vec3Copy(normal, &info.normal);
        return 1;
    }
    return 0;
}
