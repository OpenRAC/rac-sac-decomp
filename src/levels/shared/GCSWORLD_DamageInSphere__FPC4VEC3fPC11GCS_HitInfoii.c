/* GCSWORLD_DamageInSphere__FPC4VEC3fPC11GCS_HitInfoii -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_133AC8.c (commit 3470a58cb).
 */

typedef struct ContactObject ContactObject;

typedef struct {
    void (*notify)(ContactObject *, const float *, const char *, const void *);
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
extern const char G_UpVector[];
extern int GCSWORLD_FindInSphere__FPC4VEC3fii(const float *point, float range, int filter, int flags);

void GCSWORLD_DamageInSphere__FPC4VEC3fPC11GCS_HitInfoii(const float *point, float range, const void *hit, int filter, int flags)
{
    Entry **slot;
    Entry **end;
    ContactObject *item;
    Callbacks *callbacks;
    int count;

    count = GCSWORLD_FindInSphere__FPC4VEC3fii(point, range, filter, flags);
    slot = D_L24_003A31AC;
    end = slot + count;
    for (; slot != end; slot++) {
        item = (*slot)->object;
        callbacks = item->callbacks;
        if (callbacks->accept != 0 && callbacks->accept(item, point, range) == 0)
            continue;
        if (callbacks->notify != 0)
            callbacks->notify(item, point, G_UpVector, hit);
    }
}
