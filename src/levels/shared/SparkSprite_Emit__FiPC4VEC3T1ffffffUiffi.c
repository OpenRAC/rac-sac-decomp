/* SparkSprite_Emit__FiPC4VEC3T1ffffffUiffi -- 724 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one spark sprite particle and fills its record: two vectors, colour,
 * durations in whole frames, fade step per frame, a random rotation and the
 * spin. Does nothing when the emitter grants no particle.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0E4950.c.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct SparkParticle {
    VEC3 start;            /* 0x00 */
    VEC3 end;              /* 0x0C */
    short kind;            /* 0x18 */
    signed char alphaStep; /* 0x1A */
    unsigned char rate;    /* 0x1B */
    short timeA;           /* 0x1C */
    short timeB;           /* 0x1E */
    unsigned int color;    /* 0x20 */
    float unk_24;          /* 0x24 */
    float sine;            /* 0x28 */
    float cosine;          /* 0x2C */
    float spinSine;        /* 0x30 */
    float spinCosine;      /* 0x34 */
    float unk_38;          /* 0x38 */
    float unk_3C;          /* 0x3C */
    float unk_40;          /* 0x40 */
} SparkParticle;

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern float ceilf(float x);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.6566129e-10f * span + low;
}

static __inline__ int MinInt(int a, int b)
{
    return a <= b ? a : b;
}

static __inline__ int MaxInt(int a, int b)
{
    return a <= b ? b : a;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

void SparkSprite_Emit__FiPC4VEC3T1ffffffUiffi(int system, const VEC3 *start, const VEC3 *end, float a, float b,
                                              float framesA, float framesB, float spin, float c, unsigned int color,
                                              float d, float rate, int kind)
{
    SparkParticle *particle;
    int count;

    particle = (SparkParticle *)PAR_Emit__FPiii(&count, system, 1);
    if (count == 0)
        return;
    particle->unk_24 = a;
    particle->kind = kind;
    particle->color = color;
    particle->start = *start;
    particle->end = *end;
    particle->unk_3C = b;
    particle->timeA = (int)ceilf(framesA);
    particle->timeB = (int)ceilf(framesB);
    particle->unk_38 = c;
    particle->unk_40 = d;
    particle->rate = MaxInt(1, MinInt(255, (int)ceilf(rate)));
    particle->alphaStep = MaxInt(-128, MinInt(127, (int)ceilf((float)((color >> 24) & 0xFF) / framesB)));
    SinCos(RandRange(-3.1415927f, 3.1415927f), &particle->sine, &particle->cosine);
    SinCos(spin, &particle->spinSine, &particle->spinCosine);
}
