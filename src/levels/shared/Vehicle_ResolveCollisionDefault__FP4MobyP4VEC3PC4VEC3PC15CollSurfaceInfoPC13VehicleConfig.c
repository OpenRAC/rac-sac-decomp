/* Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Default answer of a vehicle to a collision: when bit 0 of the surface flags is
 * clear, the part of its horizontal impulse that points into the surface is
 * removed. Always returns 0.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Vehicle {
    char pad_00[0x34];
    VEC3 impulse;                           /* 0x34 */
} Vehicle;

typedef struct Moby {
    char pad_00[0x58];
    Vehicle *state;                         /* 0x58 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    unsigned char flags;                    /* 0x0C */
} CollSurfaceInfo;

struct VehicleConfig;

static __inline__ int IsFlag0Clear(const CollSurfaceInfo *info)
{
    return !(info->flags & 1);
}

static __inline__ float FlatDot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

/* Adds a scaled direction to a vector, height excepted. */
static __inline__ void FlatAddScaled(VEC3 *v, const VEC3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->z += dir->z * scale;
}

int Vehicle_ResolveCollisionDefault__FP4MobyP4VEC3PC4VEC3PC15CollSurfaceInfoPC13VehicleConfig(Moby *moby, VEC3 *out, const VEC3 *from, const CollSurfaceInfo *info, const struct VehicleConfig *config)
{
    Vehicle *vehicle = moby->state;
    float into = FlatDot(&info->normal, &vehicle->impulse);

    if (IsFlag0Clear(info) && into <= 0.0f)
        FlatAddScaled(&vehicle->impulse, &info->normal, -into);
    return 0;
}
