/* GCSWORLD_CollideSphere__FPfP4VEC3T1PC4VEC3fii -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1339B8.c (commit 3470a58cb).
 */

typedef struct ContactObject ContactObject;

typedef struct {
    void (*notify)(ContactObject *, const float *, const char *, int);
    int reserved;
    int (*accept)(ContactObject *, const float *, float);
    char pad_0C[4];
    int (*sweep)(char *member, float *origin, float *direction, float travel, float radius);
    int (*query)(float *range, float *point, float *normal,
                 ContactObject *object, float *center, float radius);
} Callbacks;

struct ContactObject {
    Callbacks *callbacks;
};

typedef struct {
    float center[3];
    float radius;
    char pad_10[4];
    ContactObject *object;
} Entry;

extern Entry **D_L24_003A31AC;
extern int GCSWORLD_FindInSphere__FPC4VEC3fii(const float *center, float range, int filter, int flags);
extern int IntersectSphereWithSphere__FPfP4VEC3T1PC4VEC3fT3f(float *range, float *point, float *normal,
                       float *center, float *entry_center, float radius, float entry_radius);

Entry *GCSWORLD_CollideSphere__FPfP4VEC3T1PC4VEC3fii(float *range, float *point, float *normal,
                   float *center, float initial_range, int filter, int flags)
{
    Entry **slot;
    Entry **end;
    Entry *result = 0;
    float limit;
    int count;

    count = GCSWORLD_FindInSphere__FPC4VEC3fii(center, initial_range, filter, flags);
    slot = D_L24_003A31AC;
    end = slot + count;
    limit = initial_range;
    for (; slot != end; slot++) {
        Entry *entry = *slot;
        ContactObject *object = entry->object;

        if (object->callbacks->query != 0) {
            if (object->callbacks->query(&limit, point, normal, object, center, limit))
                result = entry;
        } else {
            if (IntersectSphereWithSphere__FPfP4VEC3T1PC4VEC3fT3f(&limit, point, normal, center, entry->center, limit, entry->radius))
                result = entry;
        }
    }
    if (result != 0)
        *range = limit;
    return result;
}
