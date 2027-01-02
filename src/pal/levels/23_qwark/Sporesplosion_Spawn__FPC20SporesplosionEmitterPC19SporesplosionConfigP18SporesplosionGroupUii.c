/* Sporesplosion_Spawn__FPC20SporesplosionEmitterPC19SporesplosionConfigP18SporesplosionGroupUii -- 1232 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the particles of a spore explosion. The group receives the scaled direction of the
 * emitter and its config. Each particle starts at a random place of a dome around the emitter,
 * with a random color, angle, life, speed, size and picture. As in the retail code, the random
 * blend between the two colors adds a minimum of zero.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct FloatRange {
    float min, max;
} FloatRange;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct SporesplosionEmitter {
    FloatRange radius;                      /* 0x00 */
    VEC3 pos;                               /* 0x08 */
    VEC3 direction;                         /* 0x14 */
    float speed;                            /* 0x20 */
} SporesplosionEmitter;

typedef struct SporesplosionConfig {
    FloatRange life;                        /* 0x00, in seconds */
    FloatRange speed;                       /* 0x08 */
    FloatRange size;                        /* 0x10 */
    FloatRange spin;                        /* 0x18, per second */
    FloatRange drag;                        /* 0x20 */
    FloatRange weight;                      /* 0x28 */
    FloatRange angle;                       /* 0x30 */
    unsigned int colorFrom;                 /* 0x38 */
    unsigned int colorTo;                   /* 0x3C */
} SporesplosionConfig;

typedef struct SporesplosionGroup {
    PAR_Group group;                        /* 0x00 */
    VEC3 velocity;                          /* 0x14 */
    const SporesplosionConfig *config;      /* 0x20 */
    int total;                              /* 0x24 */
} SporesplosionGroup;

typedef struct SporesplosionParticle {
    VEC3 pos;                               /* 0x00 */
    float speed;                            /* 0x0C */
    float age;                              /* 0x10 */
    float ageRate;                          /* 0x14 */
    float size;                             /* 0x18 */
    VEC3 direction;                         /* 0x1C */
    float spin;                             /* 0x28 */
    float scale;                            /* 0x2C */
    float fall;                             /* 0x30 */
    float sine;                             /* 0x34 */
    float cosine;                           /* 0x38 */
    unsigned int color;                     /* 0x3C */
    float weight;                           /* 0x40 */
    float drag;                             /* 0x44 */
    short column;                           /* 0x48 */
    short row;                              /* 0x4A */
} SporesplosionParticle;

extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(PAR_Group *group, int system, int mode);
extern void *PAR_Emit__FPiP9PAR_Groupi(int *count, PAR_Group *group, int wanted);
extern int rand(void);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *v, float scale)
{
    out->x = base->x + v->x * scale;
    out->y = base->y + v->y * scale;
    out->z = base->z + v->z * scale;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ float RandomFloat(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ float RangeSize(const FloatRange *range)
{
    return range->max - range->min;
}

/* A random value of a range of the config or the emitter. */
static __inline__ float RandomInRange(const FloatRange *range)
{
    float min = range->min;
    float size = RangeSize(range);

    return min + size * (rand() * (1.0f / 2147483648.0f));
}

/* The share of the whole that passes per frame when all of it takes the given time. */
static __inline__ float PerFrame(float seconds, float framesPerSecond)
{
    return 1.0f / (seconds * framesPerSecond);
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, cosine, sine, ring;

    out->z = rand() * (1.0f / 1073741824.0f) - 1.0f;
    angle = rand() * (3.1415927f / 1073741824.0f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

void Sporesplosion_Spawn__FPC20SporesplosionEmitterPC19SporesplosionConfigP18SporesplosionGroupUii(const SporesplosionEmitter *emitter,
    const SporesplosionConfig *config, SporesplosionGroup *group, unsigned int wanted, int system)
{
    int count;
    SporesplosionParticle *particles;
    int i;

    PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(&group->group, system, 0);
    Scale(&group->velocity, &emitter->direction, emitter->speed);
    group->config = config;
    group->total = 0;
    count = 0;
    particles = PAR_Emit__FPiP9PAR_Groupi(&count, &group->group, wanted);
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        SporesplosionParticle *p = &particles[i];
        float angle;

        p->color = MU_LerpColor__FUiUif(config->colorFrom, config->colorTo, RandomFloat(0.0f, 1.0f));
        p->fall = 0.0f;
        p->scale = 1.0f;
        p->size = RandomInRange(&config->size);
        p->ageRate = PerFrame(RandomInRange(&config->life), 25.0f);
        p->age = 0.0f;
        p->speed = RandomInRange(&config->speed);
        p->spin = RandomInRange(&config->spin) * (1.0f / 25.0f);
        p->weight = RandomInRange(&config->weight);
        RandomDirection(&p->direction);
        p->direction.y = fabsf(p->direction.y);
        AddScaled(&p->pos, &emitter->pos, &p->direction, RandomInRange(&emitter->radius));
        angle = RandomInRange(&config->angle);
        p->sine = sinf(angle);
        p->cosine = cosf(angle);
        p->drag = RandomInRange(&config->drag);
        p->column = RandomInt(3);
        p->row = RandomInt(3);
    }
    group->total += count;
}
