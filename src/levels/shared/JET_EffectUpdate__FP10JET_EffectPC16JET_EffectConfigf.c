/* JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the object from its source rows, then for each of two rows adds a
 * rate, blended between a low and a high value, to a phase accumulator. The
 * fraction is kept as the new phase.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/08_dayni_moon/LEVEL_08_230270.c.
 */

typedef struct Key {
    float values[26];
    int owner;
    char pad_6C[8];
} Key;

typedef struct Rate {
    float lo;
    float hi;
    Key key;
} Rate;

typedef struct Src {
    char pad_00[0xB0];
    Rate r[2];
} Src;

typedef struct Dst {
    char pad_00[0x60];
    float ph[2];
} Dst;

struct Blend {
    int f0;
    int f4;
    float *key;
    float t;
};

extern float floorf(float x);
extern void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(void *a, void *b, int c);
extern void EmitParticles__FiPC23JET_FlameBlendedEmitteriff(int unused, struct Blend *p, void *q, float u, float v);

static __inline__ float Mix(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
}

void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(Dst *dst, Src *src, float t)
{
    struct Blend blend;
    struct Blend *bp;
    unsigned i;
    float *php;

    FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(dst, (char *)src + 0x10, 2);
    blend.f0 = (int)((char *)dst + 0x30);
    bp = &blend;
    blend.f4 = (int)((char *)dst + 0x48);
    blend.t = t;
    php = dst->ph;
    for (i = 0; i < 2; php++, i++) {
        Key *key;
        float v;
        float inv;
        float p, q, n;
        int owner;

        key = &src->r[i].key;
        blend.key = key->values;
        v = Mix(&src->r[i].lo, &src->r[i].hi, t);
        owner = key->owner;

        if (v != 0.0f)
            inv = 1.0f / v;
        else
            inv = 0.0f;
        p = *php;
        q = p + v;
        n = floorf(q);
        if (n > 0.0f) {
            EmitParticles__FiPC23JET_FlameBlendedEmitteriff(owner, bp, (void *)(int)n, (1.0f - p) * inv, inv);
            *php = q - n;
        } else {
            *php = q;
        }
    }
}
