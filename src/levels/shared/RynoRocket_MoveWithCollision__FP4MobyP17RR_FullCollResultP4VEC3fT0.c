/* RynoRocket_MoveWithCollision__FP4MobyP17RR_FullCollResultP4VEC3fT0 -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the rocket along a direction. A hit on anything but the rocket itself
 * or its owner fills in the hit position and returns 1, leaving the rocket.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int unk_0C;
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct RR_FullCollResult {
    CollSurfaceInfo info;           /* 0x00 */
    VEC3 pos;                       /* 0x18 */
    float distance;                 /* 0x24 */
} RR_FullCollResult;

extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *dir, float scale)
{
    out->x = a->x + dir->x * scale;
    out->y = a->y + dir->y * scale;
    out->z = a->z + dir->z * scale;
}

static __inline__ int IsType(const CollSurfaceInfo *info, int type)
{
    return info->type == type;
}

static __inline__ int IsRealHit(const CollSurfaceInfo *info, const Moby *self, const Moby *owner)
{
    return !IsType(info, 2) || (info->moby != self && info->moby != owner);
}

int RynoRocket_MoveWithCollision__FP4MobyP17RR_FullCollResultP4VEC3fT0(Moby *self, RR_FullCollResult *result, VEC3 *dir, float length, Moby *owner)
{
    VEC3 start;
    unsigned char hit;

    result->info.type = 0;
    CopyVec3(&start, &self->pos);
    hit = MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&result->distance, &result->info, &start, dir, length, 0x28, 0, 0, 0, 0);
    if (hit) {
        unsigned char blocked = IsRealHit(&result->info, self, owner);

        if (blocked) {
            AddScaled(&result->pos, &start, dir, result->distance);
            return 1;
        }
    }
    AddScaled(&self->pos, &start, dir, length);
    return 0;
}
