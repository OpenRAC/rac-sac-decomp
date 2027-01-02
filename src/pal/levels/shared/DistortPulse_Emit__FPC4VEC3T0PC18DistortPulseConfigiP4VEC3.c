/* DistortPulse_Emit__FPC4VEC3T0PC18DistortPulseConfigiP4VEC3 -- 716 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits one distortion pulse at a point: its life, size, strength and one angle are
 * random, its spin and turn angles come from the configuration. The pulse can follow a point.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct DistortPulseConfig {
    float minLife, maxLife;         /* 0x00 */
    float minSize, maxSize;         /* 0x08 */
    float minStrength, maxStrength; /* 0x10 */
    char pad_18[0x10];
    float spin;                     /* 0x28, turns per second */
    int unk_2C;
    float turn;                     /* 0x30 */
} DistortPulseConfig;

typedef struct DistortPulseParticle {
    float time;                     /* 0x00 */
    float rate;                     /* 0x04 */
    float size;                     /* 0x08 */
    VEC3 pos;                       /* 0x0C */
    VEC3 axis;                      /* 0x18 */
    float spinStepCos;              /* 0x24 */
    float spinStepSin;              /* 0x28 */
    float spinCos;                  /* 0x2C */
    float spinSin;                  /* 0x30 */
    float turnCos;                  /* 0x34 */
    float turnSin;                  /* 0x38 */
    float angleCos;                 /* 0x3C */
    float angleSin;                 /* 0x40 */
    float strength;                 /* 0x44 */
    VEC3 *follow;                   /* 0x48 */
    const DistortPulseConfig *config; /* 0x4C */
} DistortPulseParticle;

extern DistortPulseParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

void DistortPulse_Emit__FPC4VEC3T0PC18DistortPulseConfigiP4VEC3(const VEC3 *pos, const VEC3 *axis, const DistortPulseConfig *config, int system, VEC3 *follow)
{
    int count = 0;
    DistortPulseParticle *p = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        CopyVec3(&p->pos, pos);
        CopyVec3(&p->axis, axis);
        p->config = config;
        p->time = 0.0f;
        p->rate = 1.0f / (RandomRange(config->minLife, config->maxLife) * 25.0f);
        {
            float angle = config->spin * (6.2831853f * (1.0f / 25.0f));
            float cosine = cosf(angle);

            p->spinStepSin = SinFromCos(angle, cosine);
            p->spinStepCos = cosine;
        }
        p->spinSin = 0.0f;
        p->spinCos = 1.0f;
        p->size = RandomRange(config->minSize, config->maxSize);
        {
            float angle = config->turn;
            float cosine = cosf(angle);

            p->turnSin = SinFromCos(angle, cosine);
            p->turnCos = cosine;
        }
        {
            float angle = RandomRange(-3.14159265f, 3.14159265f);
            float cosine = cosf(angle);

            p->angleSin = SinFromCos(angle, cosine);
            p->angleCos = cosine;
        }
        p->follow = follow;
        p->strength = RandomRange(config->minStrength, config->maxStrength);
    }
}
