/* EmitParticles__FiPC22Confetti_SphereEmitteriff -- 1984 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits pieces of confetti from a sphere, each one in its own direction with its own size, life, speed, color,
 * cell of the texture, facing and spin.
 * As in the retail code, the random number for the height of a piece also places the next piece on its radius.
 * Adapted from rac-sac-decomp src/levels/18_qwark/EmitParticles__FiPC20Confetti_ConeEmitteriff_L18.c.
 */

typedef struct { float x, y, z; } VEC3;
extern float sqrtf(float x);
extern float fabsf(float x);

/* The look and the behavior of the pieces of confetti. */
typedef struct Confetti_Config {
    float lifeMin;                          /* 0x00 */
    float field_04;                         /* 0x04 */
    float fadeTime;                         /* 0x08 */
    float widthMin;                         /* 0x0C */
    float field_10;                         /* 0x10 */
    float heightMin;                        /* 0x14 */
    float field_18;                         /* 0x18 */
    int columns;                            /* 0x1C */
    int rows;                               /* 0x20 */
    unsigned char flag_24;                  /* 0x24 */
    float spinMin;                          /* 0x28 */
    float field_2C;                         /* 0x2C */
    float speedMin;                         /* 0x30 */
    char pad_34[0x10];
    float speedRange;                       /* 0x44: the ranges are per unit of rand() */
    float spinRange;                        /* 0x48 */
    float lifeRange;                        /* 0x4C */
    float widthRange;                       /* 0x50 */
    float heightRange;                      /* 0x54 */
    float cellWidth;                        /* 0x58 */
    float cellHeight;                       /* 0x5C */
} Confetti_Config;

typedef struct Confetti_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    const Confetti_Config *config;          /* 0x14 */
    const unsigned int *colors;             /* 0x18 */
    int numColors;                          /* 0x1C */
} Confetti_SphereEmitter;

typedef struct Confetti_Particle {
    float spinSine, spinCosine;             /* 0x00 */
    float field_08;                         /* 0x08 */
    float field_0C;                         /* 0x0C */
    VEC3 vel;                               /* 0x10 */
    int flag_1C;                            /* 0x1C */
    VEC3 spinAxis;                          /* 0x20 */
    float fadeRate;                         /* 0x2C */
    char pad_30[0x10];
    float time;                             /* 0x40 */
    float rate;                             /* 0x44 */
    const Confetti_Config *config;          /* 0x48 */
    unsigned int color;                     /* 0x4C */
    float u0, u1;                           /* 0x50 */
    float v0, v1;                           /* 0x58 */
    float height;                           /* 0x60 */
    float width;                            /* 0x64 */
    VEC3 left;                              /* 0x68 */
    VEC3 up;                                /* 0x74 */
    VEC3 at;                                /* 0x80 */
    VEC3 pos;                               /* 0x8C */
} Confetti_Particle;

extern int rand(void);
extern float cosf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *at, const VEC3 *up);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void SineCosine(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = SineOf(angle, c);

    *cosine = c;
    *sine = s;
}

static __inline__ float Max(float a, float b)
{
    float sum = a + b;
    float difference = b - a;

    return (sum + fabsf(difference)) * 0.5f;
}

/* A random number below a limit, or 0 when there is no limit. */
static __inline__ int RandBelow(int limit)
{
    return limit ? rand() % limit : 0;
}

/* A random column or row of the texture, 0 when there is no choice. */
static __inline__ int RandCell(int limit)
{
    int n = 0;

    if (limit) {
        n = rand() % limit;
    }
    return n;
}

/* Keeps an option of the configuration in the particle, as 0 or 1. */
static __inline__ void SetFlag(Confetti_Particle *p, int on)
{
    if (on) {
        p->flag_1C = 1;
    } else {
        p->flag_1C = 0;
    }
}

/* A random unit vector. */
static __inline__ void RandDirection(VEC3 *out)
{
    float turn, cosine, sine, ring;

    out->z = rand() * (2.0f * 4.656613e-10f) - 1.0f;
    turn = rand() * (6.2831855f * 4.656613e-10f) - 3.1415927f;
    cosine = cosf(turn);
    sine = SineOf(turn, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void VEC_CopyTo(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void EmitParticles__FiPC22Confetti_SphereEmitteriff(int system, const Confetti_SphereEmitter *e, int wanted, float age, float step)
{
    int count;
    float radiusRand = rand();
    const Confetti_Config *config = e->config;
    const unsigned int *colors = e->colors;
    int numColors = e->numColors;
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float speedMin = config->speedMin;
    float speedRange = config->speedRange;
    float spinMin = config->spinMin;
    float spinRange = config->spinRange;
    float lifeMin = config->lifeMin;
    float lifeRange = config->lifeRange;
    float widthMin = config->widthMin;
    float widthRange = config->widthRange;
    float heightMin = config->heightMin;
    float heightRange = config->heightRange;
    float centerX = e->center.x;
    float centerY = e->center.y;
    float centerZ = e->center.z;
    float time = age;
    Confetti_Particle *parts;
    Confetti_Particle *p;
    Confetti_Particle *end;

    do {
        parts = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0) {
            break;
        }
        p = parts;
        end = p + count;
        while (p != end) {
            float cosineRand = rand();
            float turnRand = rand();
            float speedRand = rand();
            float spinRand = rand();
            float lifeRand = rand();
            float widthRand = rand();
            float heightRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float cosine = cosineRand * (2.0f * 4.656613e-10f) + -1.0f;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            float speed = speedMin + speedRange * speedRand;
            float spin = spinMin + spinRange * spinRand;
            float life = lifeMin + lifeRange * lifeRand;
            float width = widthMin + widthRange * widthRand;
            float height = heightMin + heightRange * heightRand;
            unsigned int color = colors[RandBelow(numColors)];
            float rate, fade, fadeRate, velX, velY, velZ, posX, posY, posZ;
            float turnSine, turnCosine, ring, dirX, dirY;
            VEC3 up;

            rate = 1.0f / life;
            fade = 1.0f - (life - config->fadeTime) * rate;
            fadeRate = 1.0f / Max(fade, 0.01f);
            radiusRand = heightRand;
            turnCosine = cosf(turn);
            turnSine = SineOf(turn, turnCosine);
            ring = sqrtf(1.0f - cosine * cosine);
            dirX = turnCosine * ring;
            dirY = turnSine * ring;
            velX = dirX * speed;
            velY = dirY * speed;
            velZ = cosine * speed;
            posX = centerX + dirX * radius + velX * time;
            posY = centerY + dirY * radius + velY * time;
            posZ = centerZ + cosine * radius + velZ * time;
            RandDirection(&up);
            VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&p->left, &p->at, &up);
            VEC_CopyTo(&p->up, &up);
            VEC_Set(&p->pos, posX, posY, posZ);
            VEC_Set(&p->vel, velX, velY, velZ);
            p->time = 1.0f - time * rate;
            p->fadeRate = fadeRate;
            p->color = color;
            p->width = width;
            p->height = height;
            p->rate = rate;
            p->config = config;
            p->u0 = config->cellWidth *  RandCell(config->columns) ;
            p->u1 = p->u0 + config->cellWidth;
            p->v0 = config->cellHeight *  RandCell(config->rows) ;
            p->v1 = p->v0 + config->cellHeight;
            SetFlag(p, config->flag_24);
            p->field_08 = 1.0f;
            p->field_0C = 0.0f;
            SineCosine(spin, &p->spinSine, &p->spinCosine);
            RandDirection(&p->spinAxis);
            time += step;
            p++;
        }
        wanted -= count;
    } while (wanted > 0);
}
