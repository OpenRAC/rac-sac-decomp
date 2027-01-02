/* Sparkle_Emit__FiPC14SparkleEmitteri -- 2600 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits sparkles in random directions around a centre, each with its own colour,
 * life, distance, speed, angle and size. The unit also holds a renderer for a
 * larger particle with another layout: it ages, moves, spins and draws those as
 * rotated 2D cards. As in the retail code, its loop does not advance past a
 * particle whose delay is still running.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct Range {
    float min;                              /* 0x00 */
    float max;                              /* 0x04 */
} Range;

typedef struct SparkleConfig {
    Range life;                             /* 0x00 */
    Range size;                             /* 0x08 */
    Range speed;                            /* 0x10 */
    char pad_18[8];
    unsigned int color0;                    /* 0x20 */
    unsigned int color1;                    /* 0x24 */
    float fadeStart;                        /* 0x28 */
} SparkleConfig;

typedef struct SparkleEmitter {
    VEC3 center;                            /* 0x00 */
    Range radius;                           /* 0x0C */
    const SparkleConfig *config;            /* 0x14 */
} SparkleEmitter;

typedef struct Sparkle {
    VEC3 pos;                               /* 0x00 */
    float time;                             /* 0x0C */
    float rate;                             /* 0x10 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float sine;                             /* 0x24 */
    float cosine;                           /* 0x28 */
    float size;                             /* 0x2C */
    float fadeRate;                         /* 0x30 */
    const SparkleConfig *config;            /* 0x34 */
} Sparkle;

/* The particle the renderer behind the emitter handles. */
typedef struct SpinParticle {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    float size;                             /* 0x18 */
    float gravity;                          /* 0x1C */
    float life;                             /* 0x20 */
    float fadeStart;                        /* 0x24 */
    float fadeStep;                         /* 0x28 */
    float cosine;                           /* 0x2C */
    float sine;                             /* 0x30 */
    float stepSine;                         /* 0x34 */
    float stepCosine;                       /* 0x38 */
    float sizeStep;                         /* 0x3C */
    unsigned int color;                     /* 0x40 */
    float drag;                             /* 0x44 */
    float delay;                            /* 0x48 */
    int unk_4C;                             /* 0x4C */
} SpinParticle;

/* One block of a particle group; the group itself is the list head. */
typedef struct PAR_Block {
    struct PAR_Block *prev;                 /* 0x00 */
    struct PAR_Block *next;                 /* 0x04 */
    void *parts;                            /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Block;

typedef struct ViewInfo {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x8C];
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} ViewInfo;

typedef struct PAR_DrawContext {
    const ViewInfo *view;                   /* 0x00 */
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
extern float fabsf(float x);
extern unsigned int fptoui(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern Sparkle *PAR_Emit__FPiii(int *count, int system, int wanted);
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

/* A random number from 0 to 1. */
static __inline__ float Random(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ float RandomBetween(float min, float max)
{
    return min + (max - min) * Random();
}

static __inline__ float RandomFrom(float min, float width)
{
    return min + width * Random();
}

static __inline__ float RandomIn(const Range *range)
{
    float min = range->min;
    float width = range->max - min;

    return RandomFrom(min, width);
}

/* A random direction, spread evenly over the sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, cosine, sine, ring;

    out->z = rand() * (2.0f * 4.656613e-10f) - 1.0f;
    angle = rand() * (6.2831855f * 4.656613e-10f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *v, float scale)
{
    out->x = base->x + v->x * scale;
    out->y = base->y + v->y * scale;
    out->z = base->z + v->z * scale;
}

static __inline__ unsigned int WithAlpha(unsigned int color, unsigned int alpha)
{
    return (alpha << 24) | (color & 0xFFFFFF);
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void SetAngle(Sparkle *p, float angle)
{
    float cosine = cosf(angle);
    float sine = SineOf(angle, cosine);

    p->sine = sine;
    p->cosine = cosine;
}

void Sparkle_Emit__FiPC14SparkleEmitteri(int system, const SparkleEmitter *emitter, int wanted)
{
    VEC3 direction;
    int count = 0;
    const SparkleConfig *config = emitter->config;
    Sparkle *parts = PAR_Emit__FPiii(&count, system, wanted);
    int i;

    /* func_L18_105FD8, the renderer that follows, belongs to the same unit. */
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        Sparkle *p = &parts[i];
        float life;

        p->color = MU_LerpColor__FUiUif(config->color0, config->color1, RandomBetween(0.0f, 1.0f));
        life = RandomIn(&config->life);
        p->time = 0.0f;
        p->rate = 1.0f / (life * 25.0f);
        RandomDirection(&direction);
        AddScaled(&p->pos, &emitter->center, &direction, RandomIn(&emitter->radius));
        Scale(&p->vel, RandomIn(&config->speed), &direction);
        SetAngle(p, RandomFrom(-3.1415927f, 6.2831855f));
        p->size = RandomIn(&config->size);
        p->config = config;
        p->fadeRate = 1.0f / (1.0f - config->fadeStart);
    }
}

static int func_L18_105FD8(PAR_Vertex *vertices, int vertexCount, PAR_Block *group, const PAR_DrawContext *context)
{
    PAR_Vertex *verticesEnd = vertices + vertexCount;
    const ViewInfo *view = context->view;
    unsigned int width = context->width;
    unsigned int height = context->height;
    float limitX = view->limitX;
    float limitY = view->limitY;
    float scaleX = view->scaleX;
    float scaleY = view->scaleY;
    float m00 = view->m[0][0];
    float m01 = view->m[0][1];
    float m03 = view->m[0][3];
    float m10 = view->m[1][0];
    float m11 = view->m[1][1];
    float m13 = view->m[1][3];
    float m20 = view->m[2][0];
    float m21 = view->m[2][1];
    float m23 = view->m[2][3];
    float m30 = view->m[3][0];
    float m31 = view->m[3][1];
    float m33 = view->m[3][3];
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        SpinParticle *begin;
        SpinParticle *end;
        SpinParticle *p;

        if (verticesEnd - vertices < block->count * 6) {
            block->count = (verticesEnd - vertices) / 6;
            if (block->count == 0) {
                continue;
            }
        }
        begin = (SpinParticle *)block->parts + block->first;
        end = begin + block->count;
        p = begin;
        do {
            VEC3 pos;
            float x, y, z, w, projX, projY, inv, scale, screenX, screenY, sizeX, sizeY, x0, x1, y0, y1, edgeX, edgeY;
            float size, cosine, sine, oldCosine, oldSine, stepCosine, stepSine;
            unsigned int color;
            VEC3 *vel;

            /* The loop stays on a waiting particle until its delay is over. */
            if (p->delay != 0.0f) {
                p->delay -= 1.0f;
                if (!(p->delay <= 0.0f)) {
                    continue;
                }
                p->delay = 0.0f;
            }
            p->life -= 1.0f;
            if (p->life <= 0.0f) {
                if (p == begin) {
                    begin++;
                    p++;
                    goto check;
                }
                *p = *--end;
                continue;
            }
            if (p->life < p->fadeStart) {
                float alpha = (float)(p->color >> 24) - p->fadeStep;
                unsigned int faded;

                if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
                faded = p->color;
                p->color = WithAlpha(faded, fptoui(alpha));
            }
            vel = &p->vel;
            AddTo(&p->pos, vel);
            vel->y -= p->gravity;
            vel->x *= p->drag;
            vel->z *= p->drag;
            if (vel->y > 0.0f) {
                vel->y *= p->drag;
            }
            oldCosine = p->cosine;
            oldSine = p->sine;
            stepSine = p->stepSine;
            stepCosine = p->stepCosine;
            cosine = stepCosine * oldCosine - stepSine * oldSine;
            sine = stepCosine * oldSine + stepSine * oldCosine;
            p->cosine = cosine;
            p->sine = sine;
            x = p->pos.x;
            y = p->pos.y;
            z = p->pos.z;
            size = p->size + p->sizeStep;
            p->size = size;
            color = p->color;
            do {
                projX = x * m00 + y * m10 + z * m20 + m30;
                projY = x * m01 + y * m11 + z * m21 + m31;
                w = x * m03 + y * m13 + z * m23 + m33;
                if (w < 0.1f) {
                    goto next;
                }
                inv = 1.0f / w;
                scale = size * inv;
                screenX = projX * inv;
                screenY = projY * inv;
                sizeX = scaleX * scale;
                sizeY = scaleY * scale;
                x0 = cosine * sizeX;
                x1 = sine * sizeX;
                y0 = sine * sizeY;
                y1 = cosine * sizeY;
                edgeX = fabsf(screenX) - fabsf(x0) - fabsf(x1);
                edgeY = fabsf(screenY) - fabsf(y0) - fabsf(y1);
                if (edgeX > limitX || edgeY > limitY) {
                    goto next;
                }
            } while (0);
            pos.x = x;
            pos.y = y;
            pos.z = z;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosine, sine, 0,
                0.0f / context->width, (float)width / context->width, 0.0f / context->height, (float)height / context->height);
        next:
            p++;
        check:;
        } while (p != end);
        block->count = end - begin;
        block->first = begin - (SpinParticle *)block->parts;
    }
    return 0;
}
