/* func_L01_00ECC8 -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray from the target towards the camera and returns the distance at which
 * the camera stays clear of the world.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    void *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin,
                                                                             const VEC3 *dir, float length, int flags, int arg7, int arg8,
                                                                             unsigned int arg9);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    float x = dir->x * scale;
    float y = dir->y * scale;
    float z = dir->z * scale;

    out->x = base->x + x;
    out->y = base->y + y;
    out->z = base->z + z;
}

float func_L01_00ECC8(const VEC3 *target, const VEC3 *dir, float distance, float minDistance, float margin, float offset)
{
    VEC3 origin;
    CollSurfaceInfo info;
    float hit;

    if (distance <= minDistance)
        return minDistance;
    AddScaled(&origin, target, dir, minDistance);
    if (!MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&hit, &info, &origin, dir, distance - minDistance + margin,
                                                                        0x1020, 0, 0x10, 0))
        return distance;
    return hit + minDistance - margin - offset;
}
