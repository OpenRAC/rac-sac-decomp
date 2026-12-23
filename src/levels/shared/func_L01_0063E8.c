/* func_L01_0063E8 -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the floor under a moby that is being knocked back and returns its height;
 * without a floor, or with one that rises too far, the moby goes back to where it was.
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

typedef struct KnockbackData {
    char pad_00[0x1C];
    float startHeight;              /* 0x1C */
} KnockbackData;

extern float D_L01_002D7CC4;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *info, const VEC3 *pos,
                                                                                    float bottom, int flags, int a5);

float func_L01_0063E8(KnockbackData *self, VEC3 *pos, const VEC3 *previous, float maxStep)
{
    CollSurfaceInfo info;
    float height = 10000.0f;
    int blocked = 0;
    unsigned char hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&height, &info, pos, pos->y - D_L01_002D7CC4, 0x28, 0);

    if (hit) {
        float rise = height - (pos->y - self->startHeight);

        if (rise >= maxStep)
            blocked = 1;
    } else {
        blocked = 1;
    }
    if (blocked) {
        pos->x = previous->x;
        pos->z = previous->z;
    }
    return height;
}
