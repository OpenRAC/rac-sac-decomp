/* GU_IsOnFloor__FPC4VEC3fPfbii -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the floor under a point, starting the given height above it.
 * Stores the floor height if asked and returns 1 when the floor is within
 * that height of the point; surfaces with flag 1 count only if any surface will do.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0140B0.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;          /* 0x00 */
    unsigned short flags; /* 0x0C */
    char pad_0E[0x12];
} CollSurfaceInfo;

extern float D_L01_002D7CC4;

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *drop, CollSurfaceInfo *info,
                                                                             const VEC3 *from, float depth, int mask,
                                                                             int value);

static __inline__ unsigned char IsZero(float d)
{
    if (!(d <= 0.00001f))
        return 0;
    return 1;
}

long long GU_IsOnFloor__FPC4VEC3fPfbii(const VEC3 *pos, float height, float *floorY, int anySurface, int mask,
                                       int value)
{
    VEC3 from;
    CollSurfaceInfo info;
    float drop;
    float distance;

    from.x = pos->x;
    from.y = pos->y + height;
    from.z = pos->z;
    if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
            &drop, &info, &from, from.y - D_L01_002D7CC4, mask, value)) {
        from.y = from.y - drop;
        if (floorY)
            *floorY = from.y;
        if (!anySurface && (info.flags & 1))
            return 0;
        distance = __builtin_fabsf(from.y - pos->y);
        if (distance <= height || IsZero(distance))
            return 1;
        return 0;
    }
    if (floorY)
        *floorY = -1e30f;
    return 0;
}
