/* EnergyField_Emit__FPC23EnergyFieldPointEmitterP16EnergyFieldGroupUi -- 584 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the wanted number of energy field particles at the point of the emitter,
 * each with a random travel length, fade rate, size and colour from the
 * configuration of the group.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct FloatRange {
    float min;                              /* 0x00 */
    float max;                              /* 0x04 */
} FloatRange;

typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct EnergyFieldConfig {
    FloatRange fadeTime;                    /* 0x00, in seconds */
    FloatRange length;                      /* 0x08 */
    FloatRange size;                        /* 0x10 */
    unsigned int colorFrom;                 /* 0x18 */
    unsigned int colorTo;                   /* 0x1C */
} EnergyFieldConfig;

typedef struct EnergyFieldGroup {
    PAR_Group group;                        /* 0x00 */
    int alpha;                              /* 0x14 */
    const EnergyFieldConfig *config;        /* 0x18 */
} EnergyFieldGroup;

typedef struct EnergyFieldPointEmitter {
    VEC3 pos;                               /* 0x00 */
    VEC3 direction;                         /* 0x0C */
    float speed;                            /* 0x18 */
} EnergyFieldPointEmitter;

typedef struct EnergyFieldParticle {
    VEC3 pos;                               /* 0x00 */
    VEC3 direction;                         /* 0x0C */
    float speed;                            /* 0x18 */
    float time;                             /* 0x1C */
    float fadeRate;                         /* 0x20 */
    float endTime;                          /* 0x24 */
    float length;                           /* 0x28 */
    float size;                             /* 0x2C */
    unsigned int color;                     /* 0x30 */
} EnergyFieldParticle;

extern void *PAR_Emit__FPiP9PAR_Groupi(int *count, PAR_Group *group, int wanted);
extern int rand(void);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float RandomFloat(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ float RandomInRange(const FloatRange *range)
{
    return RandomFloat(range->min, range->max);
}

/* The share of the whole that passes per frame when all of it takes the given time. */
static __inline__ float PerFrame(float seconds, float framesPerSecond)
{
    return 1.0f / (seconds * framesPerSecond);
}

static __inline__ float Scale(float value, float scale)
{
    return value * scale;
}

void EnergyField_Emit__FPC23EnergyFieldPointEmitterP16EnergyFieldGroupUi(const EnergyFieldPointEmitter *emitter,
    EnergyFieldGroup *field, unsigned int wanted)
{
    const EnergyFieldConfig *config = field->config;
    unsigned int emitted = 0;

    if (wanted == 0) {
        return;
    }
    do {
        int count;
        int i;
        EnergyFieldParticle *p = PAR_Emit__FPiP9PAR_Groupi(&count, &field->group, wanted);

        if (count == 0) {
            break;
        }
        emitted += count;
        for (i = 0; i < count; i++, p++) {
            float length;
            float halfTime;
            float minBlend;

            CopyVec3(&p->direction, &emitter->direction);
            CopyVec3(&p->pos, &emitter->pos);
            p->speed = emitter->speed;
            length = RandomInRange(&config->length);
            minBlend = 0.0f;
            halfTime = Scale(length / emitter->speed, 0.5f);
            p->length = length;
            p->endTime = halfTime;
            p->time = -halfTime;
            p->fadeRate = PerFrame(RandomInRange(&config->fadeTime), 25.0f);
            p->size = RandomInRange(&config->size);
            p->color = MU_LerpColor__FUiUif(config->colorFrom, config->colorTo, RandomFloat(minBlend, 1.0f));
        }
    } while (emitted != wanted);
}
