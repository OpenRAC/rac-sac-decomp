/* JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigfP26JET_FlameLocalBlendedGroup -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1E9030.c (commit 3470a58cb).
 */

typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

typedef struct JET_FlameBlendedEmitter {
    void *a;
    void *b;
    void *c;
    float t;
} JET_FlameBlendedEmitter;

typedef struct Rate {
    float lo;
    float hi;
    void *tag;
    char pad[0x70];
} Rate;

typedef struct JET_FlameLocalBlendedGroup {
    char b[0x18];
} JET_FlameLocalBlendedGroup;

typedef struct JET_EffectConfig {
    char pad0[0xB0];
    Rate r[2];
} JET_EffectConfig;

typedef struct JET_Effect {
    char pad0[0x60];
    float ph[2];
} JET_Effect;

extern V3 g_zeroVec3;
extern V3 G_AtVector;
extern float floorf(float x);
extern void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(void *a, void *b, int c);
extern void EmitParticles__FP26JET_FlameLocalBlendedGroupPC23JET_FlameBlendedEmitteriff(JET_FlameLocalBlendedGroup *r, const JET_FlameBlendedEmitter *c, int n, float f, float g);

void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigfP26JET_FlameLocalBlendedGroup(JET_Effect *dst, JET_EffectConfig *src, JET_FlameLocalBlendedGroup *out, float t)
{
    V3 pts[2];
    JET_FlameBlendedEmitter ctx;
    unsigned i;
    float *php;
    JET_FlameLocalBlendedGroup *o;

    FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(dst, (char *)src + 0x10, 2);
    pts[0].x = g_zeroVec3.x;
    pts[0].y = g_zeroVec3.y;
    pts[0].z = g_zeroVec3.z;
    pts[1].x = G_AtVector.x;
    pts[1].y = G_AtVector.y;
    pts[1].z = G_AtVector.z;
    ctx.a = pts;
    ctx.b = pts;
    ctx.t = t;
    o = out;
    php = dst->ph;
    for (i = 0; i < 2; o++, php++, i++) {
        float lo;
        float v;
        float inv;
        float p, q, n;

        lo = src->r[i].lo;
        ctx.c = &src->r[i].tag;
        v = (src->r[i].hi - lo) * t + lo;

        if (v != 0.0f)
            inv = 1.0f / v;
        else
            inv = 0.0f;
        p = *php;
        q = p + v;
        n = floorf(q);
        if (n > 0.0f) {
            EmitParticles__FP26JET_FlameLocalBlendedGroupPC23JET_FlameBlendedEmitteriff(o, &ctx, (int)n, (1.0f - p) * inv, inv);
            *php = q - n;
        } else {
            *php = q;
        }
    }
}
