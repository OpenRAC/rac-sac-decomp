/* EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff -- 3252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits smoke puffs from random places on a disc: each one flies off inside a cone around the disc's
 * axis and gets a random size, life, spin and colour ramp.
 * The retail code also makes one more copy of the direction and of the place before it transforms them,
 * adds zero to the cone angle and to the distance from the centre, and draws one random number before the
 * loop without using it. The direction and the place are each cleared as a whole before their coordinates
 * are set, although only the height of the place needs it.
 */

/* The coordinates can also be read as an array. */
typedef struct VEC3 {
    union {
        struct { float x, y, z; } s;
        float v[3];
    } u;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                            /* 0x00 */
    VEC3 pos;                               /* 0x30 */
    float w;                                /* 0x3C */
} MATRIX4;

typedef struct PAR_Group PAR_Group;

/* Particles go either to a numbered system or to a private group. */
typedef struct PAR_SystemIdOrGroup {
    union {
        int system;
        PAR_Group *group;
    } target;                               /* 0x00 */
    int isGroup;                            /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct SmokeConfig {
    unsigned int startColorMin;             /* 0x00 */
    unsigned int startColorMax;             /* 0x04 */
    unsigned int endColorMin;               /* 0x08 */
    unsigned int endColorMax;               /* 0x0C */
    unsigned int lifeMin;                   /* 0x10 */
    unsigned int lifeMax;                   /* 0x14 */
    float speedMin;                         /* 0x18 */
    float speedMax;                         /* 0x1C */
    float startSizeMin;                     /* 0x20 */
    float startSizeMax;                     /* 0x24 */
    float endSizeMin;                       /* 0x28 */
    float endSizeMax;                       /* 0x2C */
    char pad_30[4];
    float spinMax;                          /* 0x34 */
    float dragMin;                          /* 0x38 */
    float dragMax;                          /* 0x3C */
} SmokeConfig;

typedef struct SmokeCircleEmitter {
    const MATRIX4 *matrix;                  /* 0x00 */
    float coneAngle;                        /* 0x04 */
    float radius;                           /* 0x08 */
    const SmokeConfig *config;              /* 0x0C */
} SmokeCircleEmitter;

typedef struct SmokeParticle {
    float life;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    char pad_20[4];
    float size;                             /* 0x24 */
    float sizeRange;                        /* 0x28 */
    float cosine;                           /* 0x2C */
    float sine;                             /* 0x30 */
    float spinCosine;                       /* 0x34 */
    float spinSine;                         /* 0x38 */
    float drag;                             /* 0x3C */
    float alphaRange;                       /* 0x40 */
    float blueRange;                        /* 0x44 */
    float greenRange;                       /* 0x48 */
    float redRange;                         /* 0x4C */
    unsigned char alpha;                    /* 0x50 */
    unsigned char blue;                     /* 0x51 */
    unsigned char green;                    /* 0x52 */
    unsigned char red;                      /* 0x53 */
} SmokeParticle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern SmokeParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern SmokeParticle *PAR_Emit__FPiP9PAR_Groupi(int *count, PAR_Group *group, int wanted);

/* A random value: the lower end of an interval plus its length, already divided by 2^31, times rand(),
 * which stays below 2^31. */
#define RANDOM_IN(low, range, random) ((low) + (range) * (random))

/* The four channels of a packed colour. */
#define COLOR_R(color) ((color) & 0xFF)
#define COLOR_G(color) (((color) >> 8) & 0xFF)
#define COLOR_B(color) (((color) >> 16) & 0xFF)
#define COLOR_A(color) (((color) >> 24) & 0xFF)

/* The sine and the cosine of an angle between -pi and pi, with one call to the cosine. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

/* out = v * scale */
static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->u.s.x = scale * v->u.s.x;
    out->u.s.y = scale * v->u.s.y;
    out->u.s.z = scale * v->u.s.z;
}

void EmitParticles__FP19PAR_SystemIdOrGroupPC18SmokeCircleEmitteriff(PAR_SystemIdOrGroup *self,
    const SmokeCircleEmitter *emitter, int wanted, float age, float step)
{
    int count;
    const SmokeConfig *config = emitter->config;
    float startSizeMin = config->startSizeMin;
    float startSizeRange = (config->startSizeMax - config->startSizeMin) * (1.0f / 2147483648.0f);
    float endSizeMin = config->endSizeMin;
    float endSizeRange = (config->endSizeMax - config->endSizeMin) * (1.0f / 2147483648.0f);
    float lifeMin = config->lifeMin;
    float lifeRange = (config->lifeMax - config->lifeMin) * (1.0f / 2147483648.0f);
    float speedMin = config->speedMin;
    float speedRange = (config->speedMax - config->speedMin) * (1.0f / 2147483648.0f);
    float coneRange = emitter->coneAngle * (1.0f / 2147483648.0f);
    float spinMin = -config->spinMax;
    float spinRange = (config->spinMax + config->spinMax) * (1.0f / 2147483648.0f);
    float dragMin = config->dragMin;
    float dragRange = (config->dragMax - config->dragMin) * (1.0f / 2147483648.0f);
    float radiusRange = emitter->radius * (1.0f / 2147483648.0f);
    const MATRIX4 *matrix = emitter->matrix;
    float startR, startG, startB, startA;
    float startRangeR, startRangeG, startRangeB, startRangeA;
    float endR, endG, endB, endA;
    float endRangeR, endRangeG, endRangeB, endRangeA;
    float startMaxR, startMaxG, startMaxB, startMaxA;
    float endMaxR, endMaxG, endMaxB, endMaxA;
    float time;

    startR = COLOR_R(config->startColorMin);
    startG = COLOR_G(config->startColorMin);
    startB = COLOR_B(config->startColorMin);
    startA = COLOR_A(config->startColorMin);
    startMaxR = COLOR_R(config->startColorMax);
    startMaxG = COLOR_G(config->startColorMax);
    startMaxB = COLOR_B(config->startColorMax);
    startMaxA = COLOR_A(config->startColorMax);
    startRangeR = (startMaxR - startR) * (1.0f / 2147483648.0f);
    startRangeG = (startMaxG - startG) * (1.0f / 2147483648.0f);
    startRangeB = (startMaxB - startB) * (1.0f / 2147483648.0f);
    startRangeA = (startMaxA - startA) * (1.0f / 2147483648.0f);
    endR = COLOR_R(config->endColorMin);
    endG = COLOR_G(config->endColorMin);
    endB = COLOR_B(config->endColorMin);
    endA = COLOR_A(config->endColorMin);
    endMaxR = COLOR_R(config->endColorMax);
    endMaxG = COLOR_G(config->endColorMax);
    endMaxB = COLOR_B(config->endColorMax);
    endMaxA = COLOR_A(config->endColorMax);
    endRangeR = (endMaxR - endR) * (1.0f / 2147483648.0f);
    endRangeG = (endMaxG - endG) * (1.0f / 2147483648.0f);
    endRangeB = (endMaxB - endB) * (1.0f / 2147483648.0f);
    endRangeA = (endMaxA - endA) * (1.0f / 2147483648.0f);
    time = age;
    rand();
    while (wanted > 0) {
        SmokeParticle *puffs;
        SmokeParticle *p;
        SmokeParticle *last;

        if (self->isGroup == 0)
            puffs = PAR_Emit__FPiii(&count, self->target.system, wanted);
        else
            puffs = PAR_Emit__FPiP9PAR_Groupi(&count, self->target.group, wanted);
        if (count == 0)
            break;
        last = puffs + count;
        for (p = puffs; p != last; p++) {
            float startColorRand = rand();
            float startSizeRand = rand();
            float endSizeRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float coneRand = rand();
            float aroundRand = rand();
            float spinRand = rand();
            float rotationRand = rand();
            float dragRand = rand();
            float endColorRand = rand();
            float distanceRand = rand();
            float angleRand = rand();
            float startSize = RANDOM_IN(startSizeMin, startSizeRange, startSizeRand);
            float endSize = RANDOM_IN(endSizeMin, endSizeRange, endSizeRand);
            float life = RANDOM_IN(lifeMin, lifeRange, lifeRand);
            float speed = RANDOM_IN(speedMin, speedRange, speedRand);
            float cone = RANDOM_IN(0.0f, coneRange, coneRand);
            float around = RANDOM_IN(-3.1415927f, 6.2831855f * (1.0f / 2147483648.0f), aroundRand);
            float spin = RANDOM_IN(spinMin, spinRange, spinRand);
            float rotation = RANDOM_IN(-3.1415927f, 6.2831855f * (1.0f / 2147483648.0f), rotationRand);
            float drag = RANDOM_IN(dragMin, dragRange, dragRand);
            float distance = RANDOM_IN(0.0f, radiusRange, distanceRand);
            float angle = RANDOM_IN(-3.1415927f, 6.2831855f * (1.0f / 2147483648.0f), angleRand);
            float sinCone, cosCone;
            float sine, cosine;
            float rate;

            SinCos(cone, &sinCone, &cosCone);
            SinCos(around, &sine, &cosine);
            {
                VEC3 local;
                VEC3 axis = { cosine * sinCone, cosCone, sine * sinCone };
                VEC3 dir;

                local = axis;
                VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&dir, matrix, &local);
                SinCos(angle, &sine, &cosine);
                {
                    VEC3 place;
                    VEC3 offset = { cosine * distance, 0.0f, sine * distance };
                    float r0 = startR + startColorRand * startRangeR;
                    float g0 = startG + startColorRand * startRangeG;
                    float b0 = startB + startColorRand * startRangeB;
                    float a0 = startA + startColorRand * startRangeA;
                    float r1 = endR + endColorRand * endRangeR;
                    float g1 = endG + endColorRand * endRangeG;
                    float b1 = endB + endColorRand * endRangeB;
                    float a1 = endA + endColorRand * endRangeA;

                    place = offset;
                    p->alpha = a1;
                    p->blue = b1;
                    p->green = g1;
                    p->red = r1;
                    p->alphaRange = a0 - a1;
                    p->blueRange = b0 - b1;
                    p->greenRange = g0 - g1;
                    p->redRange = r0 - r1;
                    rate = 1.0f / life;
                    SinCos(rotation, &p->sine, &p->cosine);
                    SinCos(spin, &p->spinSine, &p->spinCosine);
                    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&p->pos, matrix, &place);
                    VEC_Scale(&p->vel, &dir, speed);
                    p->life = 1.0f - time * rate;
                    p->rate = rate;
                    p->size = endSize;
                    p->sizeRange = startSize - endSize;
                    p->drag = drag;
                    time += step;
                }
            }
        }
        wanted -= count;
    }
}
