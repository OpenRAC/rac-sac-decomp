/* CalcShadowLightDirection__C15AglShadowCasterRC23AglTopologyRenderParamsR5AVec3 -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out one light direction for the shadow of an object: adds up the directional lights and
 * the attenuated point lights, then keeps the result from being too flat.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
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

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Every component of a times a float; the float and the result have registers of their own. */
static __inline__ vfreg EeVuScaleFloat(vfreg a, float s)
{
    int t;
    vfreg f;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(f) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(f));
    return r;
}

/* The vector operators build their result in a temporary and assign it. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

static __inline__ void Add(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

static __inline__ void Sub(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

static __inline__ void SetXYZ(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void ScaleFloat(AVec3 *out, const AVec3 *a, float s)
{
    AVec3 t;

    EeVuStore(&t, EeVuScaleFloat(EeVuLoad(a), s));
    Assign(out, &t);
}

typedef struct LightFalloff {
    float constant;                     /* 0x00 */
    float linear;                       /* 0x04 */
    float quadratic;                    /* 0x08 */
    float intensity;                    /* 0x0C */
} LightFalloff;

typedef struct LightSet {
    char pad_00[2];
    unsigned char count;                /* 0x02 */
    char pad_03[0x2D];
    int types[4];                       /* 0x30 */
    char pad_40[0x40];
    AVec3 directions[4];                /* 0x80 */
    AVec3 positions[4];                 /* 0xC0 */
    LightFalloff falloffs[4];           /* 0x100 */
} LightSet;

typedef struct AglTopologyRenderParams {
    AMtx mtx;                           /* 0x00 */
    LightSet *lights;                   /* 0x40 */
} AglTopologyRenderParams;

typedef struct AglShadowCaster AglShadowCaster;
extern const AVec3 _10AVec3Const$NEG_UNIT_Y;
extern float _23AglStencilShadowMgrBase$s_LightCosAngleLimit;

static __inline__ float Length(const AVec3 *v)
{
    return EeSqrt(Dot(v, v));
}

static __inline__ void Accumulate(AVec3 *out, const AVec3 *v, float s)
{
    AVec3 t;

    ScaleFloat(&t, v, s);
    Add(out, &t, out);
}

/* A number of a light, read through its address. */
static __inline__ float Get(const float *value)
{
    return *value;
}

/* How strongly a point light reaches a position. */
static __inline__ float GetIntensity(const LightSet *lights, int i, const AVec3 *position)
{
    AVec3 to;
    float distance;

    Sub(&to, position, &lights->positions[i]);
    distance = Length(&to);
    return 1.0f / (Get(&lights->falloffs[i].constant) + Get(&lights->falloffs[i].linear) * distance
                   + Get(&lights->falloffs[i].quadratic) * distance * distance) * Get(&lights->falloffs[i].intensity);
}

void CalcShadowLightDirection__C15AglShadowCasterRC23AglTopologyRenderParamsR5AVec3(
    const AglShadowCaster *self, const AglTopologyRenderParams *params, AVec3 *out)
{
    float zero = 0.0f;
    unsigned char i;

    SetXYZ(out, zero, zero, zero);
    for (i = 0; i < params->lights->count; i++) {
        switch (params->lights->types[i]) {
        case 2:
            Accumulate(out, &params->lights->directions[i], GetIntensity(params->lights, i, &params->mtx.r[3]));
            break;
        case 1:
            Accumulate(out, &params->lights->directions[i], Get(&params->lights->falloffs[i].intensity));
            break;
        }
    }
    Normalize(out);
    if (Dot(out, &_10AVec3Const$NEG_UNIT_Y) < _23AglStencilShadowMgrBase$s_LightCosAngleLimit) {
        float limit = _23AglStencilShadowMgrBase$s_LightCosAngleLimit;

        if (EeAbs(out->z) > 0.1f) {
            float s = EeSqrt((1.0f - limit * limit) / (out->x * out->x + out->z * out->z));
            float ratio = out->x / out->z;
            float z = out->z * s;

            SetXYZ(out, ratio * z, -limit, z);
        } else {
            float s = EeSqrt((1.0f - limit * limit) / (out->z * out->z + out->x * out->x));
            float ratio = out->z / out->x;
            float x = out->x * s;

            SetXYZ(out, x, -limit, ratio * x);
        }
    }
}
