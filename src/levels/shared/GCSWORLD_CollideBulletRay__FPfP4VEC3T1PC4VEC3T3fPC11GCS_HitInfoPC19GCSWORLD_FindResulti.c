/* GCSWORLD_CollideBulletRay__FPfP4VEC3T1PC4VEC3T3fPC11GCS_HitInfoPC19GCSWORLD_FindResulti -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a bullet ray through a list of found colliders: the nearest solid one
 * is hit and damaged, then every non-solid one on the way is damaged.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Collider Collider;
struct GCS_HitInfo;

typedef struct Callbacks {
    void (*damage)(Collider *, const VEC3 *, const VEC3 *, const struct GCS_HitInfo *);     /* 0x00 */
    int unk_04;                                                                             /* 0x04 */
    int unk_08;                                                                             /* 0x08 */
    int (*testRay)(Collider *, const VEC3 *, const VEC3 *, float);                          /* 0x0C */
    int (*testSweptSphere)(Collider *, const VEC3 *, const VEC3 *, float, float);           /* 0x10 */
    int unk_14;                                                                             /* 0x14 */
    int (*intersectRay)(float *, VEC3 *, Collider *, const VEC3 *, const VEC3 *, float);    /* 0x18 */
    int unk_1C;                                                                             /* 0x1C */
    int (*intersectSweptSphere)(float *, VEC3 *, VEC3 *, Collider *, const VEC3 *,
                                const VEC3 *, float, float);                                /* 0x20 */
} Callbacks;

struct Collider {
    const Callbacks *callbacks;
};

typedef struct GCSWORLD_FindResult {
    VEC3 center;                /* 0x00 */
    float radius;               /* 0x0C */
    unsigned int flags;         /* 0x10 */
    Collider *collider;         /* 0x14 */
} GCSWORLD_FindResult;

extern int IntersectRayWithSphere__FPfP4VEC3PC4VEC3T2fT2f(float *t, VEC3 *normal, const VEC3 *origin,
                       const VEC3 *direction, float travel, const VEC3 *center, float radius_squared);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

Collider *GCSWORLD_CollideBulletRay__FPfP4VEC3T1PC4VEC3T3fPC11GCS_HitInfoPC19GCSWORLD_FindResulti(
    float *distance, VEC3 *point, VEC3 *normal, const VEC3 *origin, const VEC3 *direction,
    float travel, const struct GCS_HitInfo *info, GCSWORLD_FindResult *const *results, int count)
{
    Collider *hit = 0;

    {
        GCSWORLD_FindResult *const *slot = results;
        GCSWORLD_FindResult *const *end = slot + count;

        for (; slot != end; slot++) {
            const GCSWORLD_FindResult *entry = *slot;
            Collider *collider = entry->collider;
            const Callbacks *callbacks = collider->callbacks;

            if (entry->flags & 2) {
                if (callbacks->intersectRay != 0) {
                    if (callbacks->intersectRay(&travel, normal, collider, origin, direction, travel))
                        hit = collider;
                } else {
                    if (IntersectRayWithSphere__FPfP4VEC3PC4VEC3T2fT2f(&travel, normal, origin, direction, travel,
                                                                   &entry->center, entry->radius * entry->radius))
                        hit = collider;
                }
            }
        }
    }
    if (hit != 0) {
        *distance = travel;
        AddScaled(point, origin, direction, travel);
        if (hit->callbacks->damage != 0)
            hit->callbacks->damage(hit, origin, direction, info);
    }
    {
        GCSWORLD_FindResult *const *slot = results;
        GCSWORLD_FindResult *const *end = slot + count;

        for (; slot != end; slot++) {
            const GCSWORLD_FindResult *entry = *slot;
            Collider *collider = entry->collider;
            const Callbacks *callbacks = collider->callbacks;

            if (!(entry->flags & 2)) {
                void (*damage)(Collider *, const VEC3 *, const VEC3 *, const struct GCS_HitInfo *) = callbacks->damage;

                if (damage != 0) {
                    if (callbacks->testRay == 0 || callbacks->testRay(collider, origin, direction, travel))
                        damage(collider, origin, direction, info);
                }
            }
        }
    }
    return hit;
}
