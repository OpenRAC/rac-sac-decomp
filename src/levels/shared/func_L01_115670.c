/* func_L01_115670 -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the straight line between two points is free: nothing is hit,
 * or the first hit lies within 0.3 of the end point.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    float pad_0C;
    void *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithGrid__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance, CollSurfaceInfo *info,
    const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance, CollSurfaceInfo *info,
    const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);

/* Makes v a unit vector and returns the length it had, or 0 when it is almost zero. */
static __inline__ float Normalize(VEC3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (length2 < 9.5367431640625e-7f) {
        return 0.0f;
    }
    length = sqrtf(length2);
    scale = 1.0f / length;
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
    return length;
}

int func_L01_115670(const VEC3 *from, const VEC3 *to, int useGrid)
{
    VEC3 dir;
    CollSurfaceInfo info;
    float distance;
    float length;
    int hit;

    dir.x = to->x - from->x;
    dir.y = to->y - from->y;
    dir.z = to->z - from->z;
    length = Normalize(&dir);
    distance = 0.0f;
    if (useGrid) {
        hit = MOBYCOLL_CollideRayWithGrid__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, from, &dir, length, 0x28, 0, 0, 0);
    } else {
        hit = MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, from, &dir, length, 0x28, 0, 0, 0);
    }
    if (!hit) {
        return 1;
    }
    return length - distance <= 0.3f;
}
