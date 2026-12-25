/* EmitParticles__FiPC17SPARK_ConeEmitteriff -- 2348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits spark particles inside a cone turned by a matrix, flying away from its
 * tip, each with its own width, life, speed and length. The smallest angle,
 * zero, is still added to the random one, as in the retail code.
 * The unit also holds the renderer of the sparkles: it ages and moves them, fades
 * them out near the end, makes their colour and size flicker at random and draws
 * them as rotated 2D cards. The result of the first rand() call is not used. The
 * first texture coordinates are zero divided by the texture size, and the upper
 * half of the packed size is masked although nothing lies above it.
 */

/* The coordinates can also be read as an array. */
typedef struct {
    union {
        struct { float x, y, z; } s;
        float v[3];
    } u;
} VEC3;
typedef struct { VEC3 row[3]; } MATRIX3;

typedef struct SPARK_Config {
    float width0, width1;                   /* 0x00 */
    float life0, life1;                     /* 0x08 */
    float speed0, speed1;                   /* 0x10 */
    float field_18;                         /* 0x18 */
    float length0, length1;                 /* 0x1C */
    unsigned int color;                     /* 0x24 */
} SPARK_Config;

typedef struct SPARK_ConeEmitter {
    MATRIX3 mtx;                            /* 0x00 */
    VEC3 center;                            /* 0x24 */
    float radius0, radius1;                 /* 0x30 */
    float angle;                            /* 0x38, half angle of the cone */
    float field_3C;                         /* 0x3C */
    const SPARK_Config *config;             /* 0x40 */
} SPARK_ConeEmitter;

typedef struct SPARK_Particle {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float width;                            /* 0x24 */
    float field_28;                         /* 0x28 */
    float length;                           /* 0x2C */
    float field_30;                         /* 0x30 */
} SPARK_Particle;

/* The particle the renderer behind the emitter handles, and its settings. */
typedef struct SparkleConfig {
    char pad_00[8];
    float endSize;                          /* 0x08 */
    char pad_0C[0xC];
    float drag;                             /* 0x18 */
    float rise;                             /* 0x1C, added to the upward speed */
    char pad_20[8];
    float fadeStart;                        /* 0x28 */
    float minFlicker;                       /* 0x2C */
} SparkleConfig;

typedef struct Sparkle {
    VEC3 pos;                               /* 0x00 */
    float time;                             /* 0x0C */
    float rate;                             /* 0x10 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float cosine;                           /* 0x24 */
    float sine;                             /* 0x28 */
    float size;                             /* 0x2C */
    float fadeRate;                         /* 0x30 */
    const SparkleConfig *config;            /* 0x34 */
} Sparkle;

/* One block of a particle group; the group itself is the list head. */
typedef struct PAR_Block {
    struct PAR_Block *prev;                 /* 0x00 */
    struct PAR_Block *next;                 /* 0x04 */
    void *parts;                            /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Block;

typedef struct PAR_DrawContext {
    const void *view;                       /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_DrawContext;

/* One vertex of the output buffer. */
typedef struct PAR_Vertex {
    int unk_00[4];                          /* 0x00 */
} PAR_Vertex;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float cosine, float sine, int flags,
    float u0, float u1, float v0, float v1);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

/* A vector as a value. */
#define MAKE_VEC3(x, y, z) \
    ({ \
        VEC3 made = { x, y, z }; \
        made; \
    })

/* Direction at an angle from the z axis, turned around it. */
#define CONE_DIRECTION(angle, turn) \
    ({ \
        float cosAngle = cosf(angle); \
        float sinAngle = SineOf(angle, cosAngle); \
        float cosTurn = cosf(turn); \
        float sinTurn = SineOf(turn, cosTurn); \
        VEC3 direction = MAKE_VEC3(sinAngle * sinTurn, sinAngle * cosTurn, cosAngle); \
        direction; \
    })

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->u.s.x = scale * in->u.s.x;
    out->u.s.y = scale * in->u.s.y;
    out->u.s.z = scale * in->u.s.z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->u.s.x = base->u.s.x + dir->u.s.x * scale;
    out->u.s.y = base->u.s.y + dir->u.s.y * scale;
    out->u.s.z = base->u.s.z + dir->u.s.z * scale;
}

void EmitParticles__FiPC17SPARK_ConeEmitteriff(int system, const SPARK_ConeEmitter *e, int wanted, float age, float step)
{
    const SPARK_Config *config = e->config;
    float radiusMin = e->radius0;
    float radiusRange = (e->radius1 - radiusMin) * 4.656613e-10f;
    float widthMin = config->width0;
    float widthRange = (config->width1 - widthMin) * 4.656613e-10f;
    float lifeMin = config->life0;
    float lifeRange = (config->life1 - lifeMin) * 4.656613e-10f;
    float speedMin = config->speed0;
    float speedRange = (config->speed1 - speedMin) * 4.656613e-10f;
    float angleRange = e->angle * 4.656613e-10f;
    float lengthMin = config->length0;
    float lengthRange = (config->length1 - lengthMin) * 4.656613e-10f;
    float field_18 = config->field_18;
    unsigned int color = config->color;
    const VEC3 *center = &e->center;
    float time = age;

    rand();
    while (wanted > 0) {
        int count;
        SPARK_Particle *parts = PAR_Emit__FPiii(&count, system, wanted);
        SPARK_Particle *p;
        SPARK_Particle *end;

        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts; p != end; p++) {
            float radiusRand = rand();
            float widthRand = rand();
            float lifeRand = rand();
            float speedRand = rand();
            float angleRand = rand();
            float turnRand = rand();
            float lengthRand = rand();
            float radius = radiusMin + radiusRange * radiusRand;
            float width = widthMin + widthRange * widthRand;
            float life = lifeMin + lifeRange * lifeRand;
            float speed = speedMin + speedRange * speedRand;
            float angle = 0.0f /* the smallest angle */ + angleRange * angleRand;
            float turn = turnRand * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            float length = lengthMin + lengthRange * lengthRand;
            VEC3 local = CONE_DIRECTION(angle, turn);
            VEC3 dir;
            float rate;

            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&dir, &e->mtx, &local);
            AddScaled(&p->pos, center, &dir, radius);
            Scale(&p->vel, &dir, speed);
            rate = 1.0f / life;
            p->time = 1.0f - time * rate;
            p->rate = rate;
            p->width = width;
            p->field_28 = field_18;
            p->length = length;
            p->color = color;
            p->field_30 = e->field_3C;
            time += step;
        }
        wanted -= count;
    }
}

static __inline__ int LerpInt(int a, int b, float t)
{
    return (int)((float)(b - a) * t) + a;
}

static __inline__ float LerpFloat(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

/* A random number from 0 to 1. */
static __inline__ float Random(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    float x = out->u.s.x + v->u.s.x;
    float y = out->u.s.y + v->u.s.y;
    float z = out->u.s.z + v->u.s.z;

    out->u.s.x = x;
    out->u.s.y = y;
    out->u.s.z = z;
}

/* A texture size packed in one word: the width in the low half. */
static __inline__ unsigned int PackedWidth(unsigned int size) { return size & 0xFFFF; }

static __inline__ unsigned int PackedHeight(unsigned int size) { return (size >> 16) & 0xFFFF; }

static int func_L18_105710(PAR_Vertex *vertices, int vertexCount, PAR_Block *group, const PAR_DrawContext *context)
{
    PAR_Vertex *verticesEnd = vertices + vertexCount;
    unsigned int texels = context->width | (context->height << 16);
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        unsigned int room = verticesEnd - vertices;
        Sparkle *p;
        Sparkle *end;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (Sparkle *)block->parts + block->first;
        end = p + block->count;
        do {
            const SparkleConfig *config;
            unsigned int color;
            float random, flicker, size, velX, velZ;
            VEC3 *vel;

            p->time += p->rate;
            if (p->time >= 1.0f) {
                *p = *--end;
                continue;
            }
            color = p->color;
            config = p->config;
            if (p->time >= config->fadeStart) {
                color = (color & 0xFFFFFF) | (LerpInt(color >> 24, 0, (p->time - config->fadeStart) * p->fadeRate) << 24);
            }
            random = Random();
            flicker = *Max(&config->minFlicker, &random);
            color = (color & 0xFFFFFF00) | LerpInt(color & 0xFF, 0, flicker);
            color = (color & 0xFFFF00FF) | (LerpInt((color >> 8) & 0xFF, 0, flicker) << 8);
            color = (color & 0xFF00FFFF) | (LerpInt((color >> 16) & 0xFF, 0, flicker) << 16);
            size = LerpFloat(p->size, config->endSize, flicker);
            vel = &p->vel;
            velX = vel->u.s.x * config->drag;
            velZ = vel->u.s.z * config->drag;
            vel->u.s.x = velX;
            vel->u.s.z = velZ;
            vel->u.s.y += config->rise;
            AddTo(&p->pos, vel);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &p->pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, p->cosine, p->sine, 0,
                0.0f / context->width, (float)PackedWidth(texels) / context->width,
                0.0f / context->height, (float)PackedHeight(texels) / context->height);
            p++;
        } while (p != end);
        block->count = end - ((Sparkle *)block->parts + block->first);
    }
    return 0;
}
