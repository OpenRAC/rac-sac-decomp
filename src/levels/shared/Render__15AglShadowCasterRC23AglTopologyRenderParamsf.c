/* Render__15AglShadowCasterRC23AglTopologyRenderParamsf -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the shadow of an object when it is close enough to the camera. The shadow fades with the
 * distance, grows with the scale of the object and uses the way of drawing chosen for all shadows.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct LightSet {
    char pad_00[2];
    unsigned char count;            /* 0x02 */
} LightSet;

typedef struct AglTopologyRenderParams {
    AMtx mtx;                       /* 0x00 */
    LightSet *lights;               /* 0x40 */
} AglTopologyRenderParams;

typedef struct AglTopologyDef {
    char pad_00[0x8020];
    float radius;                   /* 0x8020 */
} AglTopologyDef;

typedef struct AglTopology {
    AglTopologyDef *def;            /* 0x00 */
} AglTopology;

typedef struct AglShadowCaster {
    char pad_00[4];
    AglTopology *topology;          /* 0x04 */
    unsigned char isDisc;           /* 0x08 */
} AglShadowCaster;

extern AMtx D_FE_00225780;
extern float _21AglStencilShadowsBase$s_shadowFarZCull;
extern int _21AglStencilShadowsBase$s_shadowAlgorithm;
extern AVec3 _23AglStencilShadowMgrBase$s_lightVector;
extern float _23AglStencilShadowMgrBase$s_LightCosAngleLimit;
extern AVec3 *CalcScale__C4AMtxR5AVec3(const AMtx *self, AVec3 *scale);

extern void CalcShadowLightDirection__C15AglShadowCasterRC23AglTopologyRenderParamsR5AVec3(
    const AglShadowCaster *self, const AglTopologyRenderParams *params, AVec3 *out);

extern int QueryZPass__15AglShadowCasterRC5AVec3RC23AglTopologyRenderParamsf(
    AglShadowCaster *self, const AVec3 *light, const AglTopologyRenderParams *params, float radius);

extern void Render__21AglStencilShadowsBaseP15AglShadowCasterRC23AglTopologyRenderParamsRC5AVec3bf(
    AglShadowCaster *caster, const AglTopologyRenderParams *params, const AVec3 *light, int zPass, float length);

static __inline__ const AVec3 *GetPosition(const AMtx *m)
{
    return &m->r[3];
}

static __inline__ float Length(const AVec3 *v)
{
    return EeSqrt(Dot(v, v));
}

static __inline__ float Distance(const AVec3 *a, const AVec3 *b)
{
    AVec3 d;

    EeVuStore(&d, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    return Length(&d);
}

static __inline__ float Select(float test, float a, float b)
{
    return test >= 0.0f ? a : b;
}

static __inline__ float Min(float a, float b)
{
    return Select(b - a, a, b);
}

void Render__15AglShadowCasterRC23AglTopologyRenderParamsf(AglShadowCaster *self, const AglTopologyRenderParams *params,
                                                          float length)
{
    float distance = Distance(GetPosition(&params->mtx), GetPosition(&D_FE_00225780));

    if (!(distance >= _21AglStencilShadowsBase$s_shadowFarZCull)) {
        float fade = Min(_21AglStencilShadowsBase$s_shadowFarZCull - distance, 1.0f);
        AVec3 light;
        AVec3 scale;

        *(u128 *)&light = *(u128 *)&_23AglStencilShadowMgrBase$s_lightVector;
        CalcScale__C4AMtxR5AVec3(&params->mtx, &scale);
        fade *= (scale.x + scale.z) * 0.5f;
        if (self->isDisc) {
            Render__21AglStencilShadowsBaseP15AglShadowCasterRC23AglTopologyRenderParamsRC5AVec3bf(self, params, &light, 1, fade * length);
        } else {
            if (params->lights->count && _23AglStencilShadowMgrBase$s_LightCosAngleLimit != 0.0f)
                CalcShadowLightDirection__C15AglShadowCasterRC23AglTopologyRenderParamsR5AVec3(self, params, &light);
            if (_21AglStencilShadowsBase$s_shadowAlgorithm == 2) {
                int zPass = QueryZPass__15AglShadowCasterRC5AVec3RC23AglTopologyRenderParamsf(self, &light, params, self->topology->def->radius);

                Render__21AglStencilShadowsBaseP15AglShadowCasterRC23AglTopologyRenderParamsRC5AVec3bf(self, params, &light, zPass, fade);
            } else if (_21AglStencilShadowsBase$s_shadowAlgorithm == 0) {
                Render__21AglStencilShadowsBaseP15AglShadowCasterRC23AglTopologyRenderParamsRC5AVec3bf(self, params, &light, 1, fade);
            } else if (_21AglStencilShadowsBase$s_shadowAlgorithm == 1) {
                Render__21AglStencilShadowsBaseP15AglShadowCasterRC23AglTopologyRenderParamsRC5AVec3bf(self, params, &light, 0, fade);
            }
        }
    }
}
