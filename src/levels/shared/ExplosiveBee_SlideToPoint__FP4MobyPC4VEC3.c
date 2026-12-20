/* ExplosiveBee_SlideToPoint__FP4MobyPC4VEC3 -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the bee's position toward a target point by a fraction taken from its
 * link record, returning the distance to the target.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_171728.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct ExplosiveBee_Link {
    char pad00[0x4C];
    float k_4C;
};

struct ExplosiveBee_Moby {
    char pad00[0x30];
    VEC3 pos_30;
    char pad3C[0x1C];
    struct ExplosiveBee_Link *link_58;
};

extern float sqrtf(float);

static inline void VEC3_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float VEC3_Normalize(VEC3 *v)
{
    float sum = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (sum < 9.5367431640625e-07f) {
        return 0.0f;
    }
    len = sqrtf(sum);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

static inline void VEC3_AddScaled(VEC3 *dst, const VEC3 *v, float k)
{
    dst->x += v->x * k;
    dst->y += v->y * k;
    dst->z += v->z * k;
}

float ExplosiveBee_SlideToPoint__FP4MobyPC4VEC3(struct ExplosiveBee_Moby *o, const VEC3 *target)
{
    VEC3 d;
    float len;
    float k;
    struct ExplosiveBee_Link *lk;

    lk = o->link_58;
    VEC3_Sub(&d, target, &o->pos_30);
    len = VEC3_Normalize(&d);
    k = lk->k_4C;
    VEC3_AddScaled(&o->pos_30, &d, k);
    return len;
}
