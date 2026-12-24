/* EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff -- 3136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits smoke puffs from a moving point: each one flies off inside a cone around
 * the point's axis and gets a random size, life, spin and colour ramp.
 * The direction is copied twice before it is transformed and zero is added to the
 * cone angle, as in the original code.
 * One random number is drawn before the loop without being used.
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

typedef struct SmokeMovingConeEmitter {
    const MATRIX4 *matrix;                  /* 0x00 */
    float coneAngle;                        /* 0x04 */
    const SmokeConfig *config;              /* 0x08 */
    VEC3 motion;                            /* 0x0C */
    VEC3 velocity;                          /* 0x18 */
} SmokeMovingConeEmitter;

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
extern void *memset(void *dst, int value, unsigned int size);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern SmokeParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern SmokeParticle *PAR_Emit__FPiP9PAR_Groupi(int *count, PAR_Group *group, int wanted);

/* rand() goes up to 2^31. */
#define RAND_SCALE (1.0f / 2147483648.0f)

/* The four channels of a packed colour. */
#define COLOR_R(color) ((color) & 0xFF)
#define COLOR_G(color) (((color) >> 8) & 0xFF)
#define COLOR_B(color) (((color) >> 16) & 0xFF)
#define COLOR_A(color) (((color) >> 24) & 0xFF)

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* out = a + b * scale */
static __inline__ void VEC_MulAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->u.s.x = a->u.s.x + b->u.s.x * scale;
    out->u.s.y = a->u.s.y + b->u.s.y * scale;
    out->u.s.z = a->u.s.z + b->u.s.z * scale;
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->u.s.x = scale * v->u.s.x;
    out->u.s.y = scale * v->u.s.y;
    out->u.s.z = scale * v->u.s.z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->u.s.x += v->u.s.x * scale;
    out->u.s.y += v->u.s.y * scale;
    out->u.s.z += v->u.s.z * scale;
}

static __inline__ void VEC_AddTo(VEC3 *out, const VEC3 *v)
{
    out->u.s.x += v->u.s.x;
    out->u.s.y += v->u.s.y;
    out->u.s.z += v->u.s.z;
}

void EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(PAR_SystemIdOrGroup *self,
    const SmokeMovingConeEmitter *emitter, int wanted, float age, float step)
{
    int count;
    const SmokeConfig *config = emitter->config;
    float startSizeMin = config->startSizeMin;
    float startSizeRange = (config->startSizeMax - config->startSizeMin) * RAND_SCALE;
    float endSizeMin = config->endSizeMin;
    float endSizeRange = (config->endSizeMax - config->endSizeMin) * RAND_SCALE;
    float lifeMin = config->lifeMin;
    float lifeRange = (config->lifeMax - config->lifeMin) * RAND_SCALE;
    float speedMin = config->speedMin;
    float speedRange = (config->speedMax - config->speedMin) * RAND_SCALE;
    float coneRange = emitter->coneAngle * RAND_SCALE;
    float spinMin = -config->spinMax;
    float spinRange = (config->spinMax + config->spinMax) * RAND_SCALE;
    float dragMin = config->dragMin;
    float dragRange = (config->dragMax - config->dragMin) * RAND_SCALE;
    const MATRIX4 *matrix = emitter->matrix;
    float startR, startG, startB, startA;
    float startRangeR, startRangeG, startRangeB, startRangeA;
    float endR, endG, endB, endA;
    float endRangeR, endRangeG, endRangeB, endRangeA;
    float startMaxR, startMaxG, startMaxB, startMaxA;
    float endMaxR, endMaxG, endMaxB, endMaxA;
    float time;
    VEC3 local;
    VEC3 axis;

    startR = COLOR_R(config->startColorMin);
    startG = COLOR_G(config->startColorMin);
    startB = COLOR_B(config->startColorMin);
    startA = COLOR_A(config->startColorMin);
    startMaxR = COLOR_R(config->startColorMax);
    startMaxG = COLOR_G(config->startColorMax);
    startMaxB = COLOR_B(config->startColorMax);
    startMaxA = COLOR_A(config->startColorMax);
    startRangeR = (startMaxR - startR) * RAND_SCALE;
    startRangeG = (startMaxG - startG) * RAND_SCALE;
    startRangeB = (startMaxB - startB) * RAND_SCALE;
    startRangeA = (startMaxA - startA) * RAND_SCALE;
    endR = COLOR_R(config->endColorMin);
    endG = COLOR_G(config->endColorMin);
    endB = COLOR_B(config->endColorMin);
    endA = COLOR_A(config->endColorMin);
    endMaxR = COLOR_R(config->endColorMax);
    endMaxG = COLOR_G(config->endColorMax);
    endMaxB = COLOR_B(config->endColorMax);
    endMaxA = COLOR_A(config->endColorMax);
    endRangeR = (endMaxR - endR) * RAND_SCALE;
    endRangeG = (endMaxG - endG) * RAND_SCALE;
    endRangeB = (endMaxB - endB) * RAND_SCALE;
    endRangeA = (endMaxA - endA) * RAND_SCALE;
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
            float startSize = startSizeMin + startSizeRange * startSizeRand;
            float endSize = endSizeMin + endSizeRange * endSizeRand;
            float life = lifeMin + lifeRange * lifeRand;
            float speed = speedMin + speedRange * speedRand;
            float cone = coneRange * coneRand + 0.0f;
            float around = aroundRand * (6.2831855f * RAND_SCALE) + -3.1415927f;
            float spin = spinMin + spinRange * spinRand;
            float rotation = rotationRand * (6.2831855f * RAND_SCALE) + -3.1415927f;
            float drag = dragMin + dragRange * dragRand;
            float cosCone = cosf(cone);
            float sinCone = SinFromCos(cone, cosCone);
            float cosAround = cosf(around);
            float sinAround = SinFromCos(around, cosAround);
            float rate = 1.0f / life;
            VEC3 dir = { cosAround * sinCone, cosCone, sinAround * sinCone };

            axis = dir;
            local = axis;
            VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&dir, matrix, &local);
            {
                float r0 = startR + startColorRand * startRangeR;
                float g0 = startG + startColorRand * startRangeG;
                float b0 = startB + startColorRand * startRangeB;
                float a0 = startA + startColorRand * startRangeA;
                float r1 = endR + endColorRand * endRangeR;
                float g1 = endG + endColorRand * endRangeG;
                float b1 = endB + endColorRand * endRangeB;
                float a1 = endA + endColorRand * endRangeA;
                float cosine, sine;

                p->alphaRange = a0 - a1;
                p->blueRange = b0 - b1;
                p->greenRange = g0 - g1;
                p->redRange = r0 - r1;
                p->alpha = a1;
                p->blue = b1;
                p->green = g1;
                p->red = r1;
                cosine = cosf(rotation);
                sine = SinFromCos(rotation, cosine);
                p->cosine = cosine;
                p->sine = sine;
                cosine = cosf(spin);
                sine = SinFromCos(spin, cosine);
                p->spinSine = sine;
                p->spinCosine = cosine;
                VEC_MulAdd(&p->pos, &matrix->pos, &emitter->motion, time);
                VEC_Scale(&p->vel, &dir, speed);
                VEC_AddScaled(&p->pos, &p->vel, time);
                VEC_AddTo(&p->vel, &emitter->velocity);
                p->life = 1.0f - time * rate;
                p->rate = rate;
                p->size = endSize;
                p->sizeRange = startSize - endSize;
                p->drag = drag;
                time += step;
            }
        }
        wanted -= count;
    }
}
