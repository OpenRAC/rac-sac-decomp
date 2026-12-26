/* EvaluateLighting__C16AglIPtlContainerR7ApeRGBARC4AMtxP8AglLight -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the light that reaches the particles of a container and tints a color with it: the ambient light plus
 * the color of every lamp, times one or, for a point lamp, times a factor that gets smaller with the distance and is
 * never negative. The sum is kept between zero and one before it becomes a color. The fourth component of the vectors
 * is computed like the others. The retail code also stores the vector results in temporaries on the stack that are
 * not read again.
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

/* base + a * s, with the x component of s, through the accumulator. */
static __inline__ vfreg EeVuMAddX(vfreg base, vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vadda.xyzw ACC,$vf0,%1\n\tvmaddx.xyzw %0,%2,%3x" : "=j"(r) : "j"(base), "j"(a), "j"(s));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecSetDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ float VecLength(const AVec3 *a)
{
    return EeSqrt(VecDot(a, a));
}

/* Every component of a, but not less than zero: the first hardwired vector register holds the zero. */
static __inline__ vfreg EeVuMaxZero(vfreg a)
{
    vfreg r;

    __asm__("vmaxx.xyzw %0,%1,$vf0x" : "=j"(r) : "j"(a));
    return r;
}

/* Every component of a, but not more than one: the same register holds the one. */
static __inline__ vfreg EeVuMinOne(vfreg a)
{
    vfreg r;

    __asm__("vminiw.xyzw %0,%1,$vf0w" : "=j"(r) : "j"(a));
    return r;
}

typedef struct ApeRGBA {
    unsigned char r, g, b, a;
} ApeRGBA;

typedef struct LightFactors {
    float attenuation[3];           /* 0x00: constant, by distance, not used here */
    float intensity;                /* 0x0C */
} LightFactors;

typedef struct AglLight {
    char unk_00[2];
    unsigned char count;            /* 0x02 */
    char unk_03[0x1D];
    AVec3 ambient;                  /* 0x20 */
    int type[4];                    /* 0x30: 2 for a point lamp */
    AVec3 color[4];                 /* 0x40 */
    AVec3 direction[4];             /* 0x80 */
    AVec3 position[4];              /* 0xC0 */
    LightFactors factors[4];        /* 0x100 */
} AglLight;

extern "C" AVec3 *__as__5AVec4RC5AVec3(AVec3 *out, const AVec3 *in);
extern "C" void Set__7ApeRGBAffff(ApeRGBA *out, float r, float g, float b, float a);

static __inline__ void AddLight(AVec3 *total, const AVec3 *color, float amount)
{
    AVec3 result;

    EeVuStore(&result, EeVuMAddX(EeVuLoad(total), EeVuLoad(color), EeVuFromFloat(amount)));
    EeVuStore(total, EeVuLoad(&result));
}

static __inline__ float Attenuate(const LightFactors *factors, float distance)
{
    return factors->intensity / (factors->attenuation[0] + factors->attenuation[1] * distance);
}

static __inline__ void AddPointLight(AVec3 *total, const AVec3 *color, const AglLight *light, unsigned int i,
    const AVec3 *place)
{
    AVec3 way;

    VecSetDifference(&way, &light->position[i], place);
    AddLight(total, color, Attenuate(&light->factors[i], VecLength(&way)) >? 0.0f);
}

static __inline__ void Clamp(AVec3 *v)
{
    AVec3 low;
    AVec3 high;

    EeVuStore(&low, EeVuMaxZero(EeVuLoad(v)));
    EeVuStore(v, EeVuLoad(&low));
    EeVuStore(&high, EeVuMinOne(EeVuLoad(v)));
    EeVuStore(v, EeVuLoad(&high));
}

static __inline__ void Tint(ApeRGBA *color, const ApeRGBA *by)
{
    color->r = color->r * by->r >> 8;
    color->g = color->g * by->g >> 8;
    color->b = color->b * by->b >> 8;
    color->a = color->a * by->a >> 8;
}

static __inline__ void TintBy(ApeRGBA *color, const AVec3 *light)
{
    ApeRGBA tint;
    AVec3 rgba;

    __as__5AVec4RC5AVec3(&rgba, light);
    Set__7ApeRGBAffff(&tint, rgba.x, rgba.y, rgba.z, rgba.w);
    Tint(color, &tint);
}

extern "C" void EvaluateLighting__C16AglIPtlContainerR7ApeRGBARC4AMtxP8AglLight(const void *self, ApeRGBA *color, const AMtx *mtx,
    const AglLight *light)
{
    AVec3 total;
    unsigned int i;

    VecCopy(&total, &light->ambient);
    for (i = 0; i < light->count; i++) {
        const AVec3 *lamp = &light->color[i];

        if (light->type[i] == 2) {
            AddPointLight(&total, lamp, light, i, &mtx->r[3]);
        } else {
            AddLight(&total, lamp, 1.0f);
        }
    }
    Clamp(&total);
    TintBy(color, &total);
}
