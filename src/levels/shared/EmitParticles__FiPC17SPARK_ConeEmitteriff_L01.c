/* EmitParticles__FiPC17SPARK_ConeEmitteriff -- 2792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits spark particles inside a cone turned by a matrix, flying away from its
 * tip, each with its own width, life, speed and length. The smallest angle,
 * zero, is still added to the random one, as in the retail code.
 * The unit also holds a renderer for a larger particle with another layout: it
 * ages, moves, spins and draws those as rotated 2D cards. As in the retail code,
 * its loop does not advance past a particle whose delay is still running. The
 * result of the first rand() call is not used. The first texture coordinates are
 * zero divided by the texture size.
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
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern float fabsf(float x);
extern unsigned int fptoui(float x);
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

static __inline__ unsigned int WithAlpha(unsigned int color, unsigned int alpha)
{
    return (alpha << 24) | (color & 0xFFFFFF);
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *v)
{
    out->u.s.x += v->u.s.x;
    out->u.s.y += v->u.s.y;
    out->u.s.z += v->u.s.z;
}

static int func_L01_155EC8(PAR_Vertex *vertices, int vertexCount, PAR_Block *group, const PAR_DrawContext *context)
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
                    continue;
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
            vel->u.s.y -= p->gravity;
            vel->u.s.x *= p->drag;
            vel->u.s.z *= p->drag;
            if (vel->u.s.y > 0.0f) {
                vel->u.s.y *= p->drag;
            }
            oldCosine = p->cosine;
            oldSine = p->sine;
            stepSine = p->stepSine;
            stepCosine = p->stepCosine;
            cosine = stepCosine * oldCosine - stepSine * oldSine;
            sine = stepCosine * oldSine + stepSine * oldCosine;
            p->cosine = cosine;
            p->sine = sine;
            x = p->pos.u.s.x;
            y = p->pos.u.s.y;
            z = p->pos.u.s.z;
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
            pos.u.s.x = x;
            pos.u.s.y = y;
            pos.u.s.z = z;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosine, sine, 0,
                0.0f / context->width, (float)width / context->width, 0.0f / context->height, (float)height / context->height);
        next:
            p++;
        } while (p != end);
        block->count = end - begin;
        block->first = begin - (SpinParticle *)block->parts;
    }
    return 0;
}
