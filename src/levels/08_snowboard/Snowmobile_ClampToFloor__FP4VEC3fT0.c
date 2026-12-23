/* Snowmobile_ClampToFloor__FP4VEC3fT0 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops a position onto the ground when the ground lies within the given
 * height, optionally giving back the surface normal. Returns whether it did.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int pad_0C;
    void *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

/* A tuning value read from memory at every use. */
typedef struct FloatValue {
    float value;
} FloatValue;

extern FloatValue D_L08_0024E844;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance,
    CollSurfaceInfo *info, const VEC3 *pos, float bottom, int mask, int flags);

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int Snowmobile_ClampToFloor__FP4VEC3fT0(VEC3 *pos, float height, VEC3 *normal)
{
    CollSurfaceInfo info;
    float distance;

    pos->y += height;
    if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info,
            pos, pos->y - D_L08_0024E844.value, 0x78, 0)) {
        if (distance < height + height) {
            pos->y -= distance;
            if (normal != 0) {
                CopyVector(normal, &info.normal);
            }
            return 1;
        }
    }
    return 0;
}
