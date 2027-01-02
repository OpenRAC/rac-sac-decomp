/* Drip_Emit__FP11DripEmitterPC10DripConfigUii -- 880 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits drips from random points around an emitter, each with its own
 * lifetime and four other values drawn from the ranges of the configuration.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct FloatRange {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} FloatRange;

typedef struct DripEmitter {
    VEC3 center;                    /* 0x00 */
    FloatRange radius;              /* 0x0C */
    float field_14;                 /* 0x14 */
} DripEmitter;

typedef struct DripConfig {
    FloatRange range_00;            /* 0x00 */
    FloatRange range_08;            /* 0x08 */
    FloatRange range_10;            /* 0x10 */
    FloatRange range_18;            /* 0x18 */
    char pad_20[8];
    FloatRange lifetime;            /* 0x28, in seconds */
} DripConfig;

typedef struct DripParticle {
    const DripConfig *config;       /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    float field_10;                 /* 0x10 */
    float field_14;                 /* 0x14 */
    float field_18;                 /* 0x18 */
    float field_1C;                 /* 0x1C */
    float field_20;                 /* 0x20 */
    float field_24;                 /* 0x24 */
    float field_28;                 /* 0x28 */
    float field_2C;                 /* 0x2C */
    float ageStep;                  /* 0x30 */
    float age;                      /* 0x34 */
    unsigned char field_38;         /* 0x38 */
} DripParticle;

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

/* rand() goes up to 2^31. */
static __inline__ float RandomInRange(const FloatRange *range)
{
    float min = range->min;
    float span = range->max - min;

    return min + span * (rand() * 4.6566128730773926e-10f);
}

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, cosine, sine, scale;

    out->z = rand() * (2.0f * 4.6566128730773926e-10f) - 1.0f;
    angle = rand() * (6.2831853f * 4.6566128730773926e-10f) - 3.14159265f;
    cosine = cosf(angle);
    sine = SinFromCos(angle, cosine);
    scale = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * scale;
    out->y = sine * scale;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

void Drip_Emit__FP11DripEmitterPC10DripConfigUii(DripEmitter *emitter, const DripConfig *config,
                                                 unsigned int wanted, int system)
{
    int count = 0;
    DripParticle *drips = PAR_Emit__FPiii(&count, system, wanted);
    int i;

    if (count == 0)
        return;
    for (i = 0; i < count; i++) {
        DripParticle *drip = &drips[i];
        float lifetime;

        drip->field_38 = 0;
        drip->field_14 = RandomInRange(&config->range_00);
        drip->field_18 = RandomInRange(&config->range_08);
        drip->field_20 = RandomInRange(&config->range_10);
        drip->field_24 = RandomInRange(&config->range_18);
        drip->config = config;
        drip->field_2C = emitter->field_14;
        lifetime = RandomInRange(&config->lifetime);
        drip->ageStep = 1.0f / (lifetime * 25.0f);
        drip->field_10 = 0.0f;
        drip->age = 0.0f;
        drip->field_1C = 0.0f;
        drip->field_28 = 0.0f;
        RandomDirection(&drip->pos);
        AddScaled(&drip->pos, &emitter->center, &drip->pos, RandomInRange(&emitter->radius));
    }
}
