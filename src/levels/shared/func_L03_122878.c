/* func_L03_122878 -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an object along its direction for one step. When the ray cast over the
 * step hits something other than the object and its owner, the hit point is
 * stored in the result; otherwise the object is moved to the end of the step.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    char pad_0C[0x4];
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

typedef struct MoveHit {
    CollSurfaceInfo info;                   /* 0x00 */
    VEC3 pos;                               /* 0x18 */
    float distance;                         /* 0x24 */
} MoveHit;

extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float length)
{
    out->x = from->x + dir->x * length;
    out->y = from->y + dir->y * length;
    out->z = from->z + dir->z * length;
}

static __inline__ int IsSurfaceType(const CollSurfaceInfo *info, int type)
{
    return info->type == type;
}

/* A truth value as returned by the collision tests. */
typedef struct Flag {
    unsigned char value;                    /* 0x00 */
} Flag;

static __inline__ Flag HitsOther(const MoveHit *hit, const Moby *self, const Moby *owner)
{
    Flag other;

    other.value = 0;
    if (!IsSurfaceType(&hit->info, 2) || (hit->info.moby != self && hit->info.moby != owner)) {
        other.value = 1;
    }
    return other;
}

int func_L03_122878(Moby *self, MoveHit *hit, const VEC3 *dir, float length, const Moby *owner)
{
    VEC3 from;
    unsigned char blocked;

    CopyVec3(&from, &self->pos);

    blocked = MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hit->distance, &hit->info, &from, dir, length, 0x28, 0, 0, 0, 0);
    if (blocked && HitsOther(hit, self, owner).value) {
        PointAlong(&hit->pos, &from, dir, hit->distance);
        return 1;
    }
    PointAlong(&self->pos, &from, dir, length);
    return 0;
}
