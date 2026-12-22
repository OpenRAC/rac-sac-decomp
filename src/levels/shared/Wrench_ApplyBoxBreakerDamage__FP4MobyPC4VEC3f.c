/* Wrench_ApplyBoxBreakerDamage__FP4MobyPC4VEC3f -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages every breakable moby around a point: each one that handles damage gets it
 * with the unit direction from itself to the point.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef struct MobyHandlers {
    char pad_00[0x20];
    int (*damage)(Moby *moby, int type, int strength, const VEC3 *position, float amount,
                  const VEC3 *direction, Moby *source);     /* 0x20 */
} MobyHandlers;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[4];
    const MobyHandlers *type;       /* 0x40 */
};

extern float sqrtf(float x);

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *center, float radius, int required, int any, int excluded,
    int category);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Gives a vector a new length, unless it is almost zero. */
static __inline__ void SetLength(VEC3 *v, float length)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length2 < 9.5367432e-07f)) {
        float scale = length / sqrtf(length2);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Wrench_ApplyBoxBreakerDamage__FP4MobyPC4VEC3f(Moby *source, const VEC3 *center, float scale)
{
    float one = 1.0f;
    Moby *mobys[32];
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        mobys, 32, center, scale * 9.0f + one, 0x129, 0x101, 0x30, 1);
    int i;

    for (i = 0; i < count; i++) {
        Moby *moby = mobys[i];

        if (moby->type != 0 && moby->type->damage != 0) {
            VEC3 direction;

            Sub(&direction, center, &moby->position);
            SetLength(&direction, one);
            moby->type->damage(moby, 0, 2, &moby->position, 0.0f, &direction, source);
        }
    }
}
