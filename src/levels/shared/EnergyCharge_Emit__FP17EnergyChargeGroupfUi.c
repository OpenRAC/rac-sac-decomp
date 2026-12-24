/* EnergyCharge_Emit__FP17EnergyChargeGroupfUi -- 832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the particles of a charge-up effect: each one lies in a random direction around the center, at the
 * given radius, with a random speed, size, heading and spin.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct EnergyChargeConfig {
    char pad_00[0x18];
    float speedMin;                         /* 0x18 */
    float speedMax;                         /* 0x1C */
    float sizeMin;                          /* 0x20 */
    float sizeMax;                          /* 0x24 */
    float spinMin;                          /* 0x28 */
    float spinMax;                          /* 0x2C */
} EnergyChargeConfig;

typedef struct EnergyChargeGroup {
    char pad_00[0x14];
    VEC3 pos;                               /* 0x14 */
    float size;                             /* 0x20 */
    const EnergyChargeConfig *config;       /* 0x24 */
} EnergyChargeGroup;

typedef struct EnergyChargeParticle {
    VEC3 direction;                         /* 0x00 */
    float age;                              /* 0x0C */
    float speed;                            /* 0x10 */
    float size;                             /* 0x14 */
    float radius;                           /* 0x18 */
    float cosHeading;                       /* 0x1C */
    float sinHeading;                       /* 0x20 */
    float cosSpin;                          /* 0x24 */
    float sinSpin;                          /* 0x28 */
    unsigned char unk_2C;                   /* 0x2C */
} EnergyChargeParticle;

extern EnergyChargeParticle *PAR_Emit__FPiP9PAR_Groupi(int *count, EnergyChargeGroup *group, int wanted);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    *cosine = cosf(angle);
    *sine = SinFromCos(angle, *cosine);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* A random point of the unit sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float theta, cosine, sine, ring;

    out->z = (float)rand() * (2.0f / 2147483648.0f) - 1.0f;
    theta = (float)rand() * (6.2831853f / 2147483648.0f) - 3.14159265f;
    cosine = cosf(theta);
    sine = SinFromCos(theta, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

void EnergyCharge_Emit__FP17EnergyChargeGroupfUi(EnergyChargeGroup *group, float radius, unsigned int wanted)
{
    const EnergyChargeConfig *config = group->config;
    int count = 0;
    EnergyChargeParticle *particles = PAR_Emit__FPiP9PAR_Groupi(&count, group, wanted);
    int i;

    for (i = 0; i < count; i++) {
        EnergyChargeParticle *p = &particles[i];
        VEC3 direction;
        float cosine, sine;

        RandomDirection(&direction);
        Copy(&p->direction, &direction);
        p->unk_2C = 0;
        p->age = 0.0f;
        p->speed = RandomRange(config->speedMin, config->speedMax);
        p->size = RandomRange(config->sizeMin, config->sizeMax);
        p->radius = radius;
        SinCos(RandomRange(-3.14159265f, 3.14159265f), &sine, &cosine);
        p->sinHeading = sine;
        p->cosHeading = cosine;
        SinCos(RandomRange(config->spinMin, config->spinMax), &sine, &cosine);
        p->sinSpin = sine;
        p->cosSpin = cosine;
    }
}
