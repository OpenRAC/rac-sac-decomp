/* GCSWORLD_CollideBulletSweptSphere__FPfP4VEC3T1PC4VEC3T3ffPC11GCS_HitInfoPC19GCSWORLD_FindResulti -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps a bullet sphere through a list of found colliders: the nearest solid
 * one is hit and damaged, then every non-solid one on the way is damaged.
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

extern int IntersectSweptSphereWithSphere__FPfP4VEC3T1PC4VEC3T3ffT3f(float *t, VEC3 *point, VEC3 *normal,
                       const VEC3 *origin, const VEC3 *direction, float travel, float radius,
                       const VEC3 *center, float center_radius);

Collider *GCSWORLD_CollideBulletSweptSphere__FPfP4VEC3T1PC4VEC3T3ffPC11GCS_HitInfoPC19GCSWORLD_FindResulti(
    float *distance, VEC3 *point, VEC3 *normal, const VEC3 *origin, const VEC3 *direction,
    float travel, float radius, const struct GCS_HitInfo *info, GCSWORLD_FindResult *const *results, int count)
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
                if (callbacks->intersectSweptSphere != 0) {
                    if (callbacks->intersectSweptSphere(&travel, point, normal, collider, origin, direction, travel, radius))
                        hit = collider;
                } else {
                    if (IntersectSweptSphereWithSphere__FPfP4VEC3T1PC4VEC3T3ffT3f(&travel, point, normal, origin, direction,
                                                                              travel, radius, &entry->center, entry->radius))
                        hit = collider;
                }
            }
        }
    }
    if (hit != 0) {
        *distance = travel;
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
                    if (callbacks->testSweptSphere == 0 || callbacks->testSweptSphere(collider, origin, direction, travel, radius))
                        damage(collider, origin, direction, info);
                }
            }
        }
    }
    return hit;
}
