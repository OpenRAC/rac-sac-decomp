/* DamCranePipes_Fall__FP4MobyfP4VEC3fii -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the pipes as a sphere resting on their position; returns 1 when they land on flat ground.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GU_Fall__FP6SphereP4VEC3fii.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    char pad_40[0x3B];
    unsigned char group;            /* 0x7B */
} Moby;

typedef struct Sphere {
    VEC3 pos;                       /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    struct Moby *moby;              /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    void *p0, void *p1, void *p2, void *p3, void *p4, CollSurfaceInfo *hit, const VEC3 *centre, float radius, int a, int b,
    int c, unsigned int d, int e);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *delta)
{
    out->x += delta->x;
    out->y += delta->y;
    out->z += delta->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetLowered(VEC3 *out, const VEC3 *in, float height)
{
    Set(out, in->x, in->y - height, in->z);
}

/* Steeper ground than this lets the pipes slide on. */
static __inline__ int IsFlat(const CollSurfaceInfo *hit)
{
    return 0.9f <= hit->normal.y;
}

int DamCranePipes_Fall__FP4MobyfP4VEC3fii(Moby *self, float radius, VEC3 *velocity, float gravity, int formFlags,
                                          int typeFlags)
{
    VEC3 *pos = &self->pos;
    Sphere sphere;
    VEC4 resolved;
    CollSurfaceInfo hit;
    VEC4 p1;
    VEC4 p2;
    VEC4 p3;
    VEC4 p4;
    int landed = 0;

    CopyVector(&sphere.pos, pos);
    sphere.radius = radius;
    sphere.pos.y += radius;
    velocity->y -= gravity;
    Add(&sphere.pos, velocity);
    hit.type = 0;
    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
            &resolved, &p1, &p2, &p3, &p4, &hit, &sphere.pos, sphere.radius, formFlags, typeFlags, 0, 1 << self->group,
            1)) {
        Set(&sphere.pos, resolved.x, resolved.y, resolved.z);
        landed = IsFlat(&hit);
    }
    SetLowered(pos, &sphere.pos, radius);
    return landed;
}
