/* ProcessLights__11ApeInstance -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the ambient light and up to four other lights of an instance to its light data. A
 * place without a light gets the type 3 and a zero color. As in the retail code, every computed
 * vector is also stored in a temporary; only the one that is normalized is read again.
 */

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

/* Every component of a times the x component of s. */
static __inline__ vfreg EeVuMulX(vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(s));
    return r;
}

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

static __inline__ vfreg EeVuNeg(vfreg a)
{
    vfreg r;

    __asm__("vsub.xyzw %0,$vf0,%1" : "=j"(r) : "j"(a));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);

typedef struct ApeLightDef {
    int unk_00[28];             /* 0x00 */
    int type;                   /* 0x70: 1 for a directional, 2 for a point light */
    int unk_74[3];              /* 0x74 */
    AVec3 color;                /* 0x80 */
    float intensity;            /* 0x90 */
    float attenuation[3];       /* 0x94 */
} ApeLightDef;

typedef struct ApeLightInstance {
    int unk_00[28];             /* 0x00 */
    AVec3 direction;            /* 0x70 */
    AVec3 position;             /* 0x80 */
    int unk_90[15];             /* 0x90 */
    const ApeLightDef *def;     /* 0xCC */
} ApeLightInstance;

typedef struct LightFactors {
    float attenuation[3];       /* 0x00 */
    float intensity;            /* 0x0C */
} LightFactors;

typedef struct AglLight {
    int unk_00[2];              /* 0x00 */
    const ApeLightInstance *ambientLight; /* 0x08 */
    const ApeLightInstance *light[4]; /* 0x0C */
    int unk_1C;                 /* 0x1C */
    AVec3 ambient;              /* 0x20 */
    int type[4];                /* 0x30 */
    AVec3 color[4];             /* 0x40 */
    AVec3 direction[4];         /* 0x80 */
    AVec3 position[4];          /* 0xC0 */
    LightFactors factors[4];    /* 0x100 */
} AglLight;

typedef struct ApeInstance {
    int unk_00[32];             /* 0x000 */
    AVec3 position;             /* 0x080 */
    int unk_90[32];             /* 0x090 */
    AglLight *lights;           /* 0x110 */
} ApeInstance;

extern const AVec3 _10AVec3Const$ZERO;
extern const AVec3 _10AVec3Const$UNIT_X;

static __inline__ void VecNormalize(AVec3 *vec)
{
    float scale = 1.0f;

    scale = EeRsqrt(scale, VecDot(vec, vec));
    __aml__5AVec3f(vec, scale);
}

static __inline__ void VecNegate(AVec3 *out, const AVec3 *a)
{
    AVec3 result;

    EeVuStore(&result, EeVuNeg(EeVuLoad(a)));
    VecCopy(out, &result);
}

static __inline__ void SetAmbient(AVec3 *out, const ApeLightDef *def)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(&def->color), EeVuFromFloat(def->intensity < 1.0f ? def->intensity : 1.0f)));
    VecCopy(out, &result);
}

static __inline__ AVec3 *VecUnitDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 offset;
    AVec3 unit;

    VecDifference(&offset, a, b);
    VecCopy(&unit, &offset);
    VecNormalize(&unit);
    VecCopy(out, &unit);
    return out;
}

static __inline__ void SetFactors(LightFactors *out, float a0, float a1, float a2, float intensity)
{
    out->attenuation[0] = a0;
    out->attenuation[1] = a1;
    out->attenuation[2] = a2;
    out->intensity = intensity;
}

void ProcessLights__11ApeInstance(ApeInstance *self)
{
    int i;

    VecCopy(&self->lights->ambient, &_10AVec3Const$ZERO);
    if (self->lights->ambientLight != 0) {
        SetAmbient(&self->lights->ambient, self->lights->ambientLight->def);
    }
    for (i = 0; i < 4; i++) {
        const ApeLightInstance *light = self->lights->light[i];

        if (light != 0) {
            const ApeLightDef *def = light->def;

            self->lights->type[i] = def->type;
            switch (def->type) {
            case 1:
                VecNegate(&self->lights->direction[i], &light->direction);
                VecCopy(&self->lights->color[i], &def->color);
                SetFactors(&self->lights->factors[i], def->attenuation[0], def->attenuation[1], def->attenuation[2], def->intensity);
                break;
            case 2: {
                AVec3 direction;

                VecCopy(&self->lights->position[i], &light->position);
                VecUnitDifference(&direction, &self->position, &light->position);
                VecCopy(&self->lights->direction[i], &direction);
                VecCopy(&self->lights->color[i], &def->color);
                SetFactors(&self->lights->factors[i], def->attenuation[0], def->attenuation[1], def->attenuation[2], def->intensity);
                break;
            }
            }
        } else {
            self->lights->type[i] = 3;
            VecCopy(&self->lights->color[i], &_10AVec3Const$ZERO);
            VecCopy(&self->lights->direction[i], &_10AVec3Const$UNIT_X);
        }
    }
}
