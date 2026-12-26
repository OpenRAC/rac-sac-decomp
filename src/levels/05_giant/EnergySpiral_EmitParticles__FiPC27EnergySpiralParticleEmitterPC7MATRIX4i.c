/* EnergySpiral_EmitParticles__FiPC27EnergySpiralParticleEmitterPC7MATRIX4i -- 2044 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the particles of an energy spiral: each one starts at a random place of a circle around the axis of the
 * matrix, moves away from it and turns while its size and its color change, and lives for a random number of
 * frames. The second function ages the glints of the system declared next in the module and writes the two corners
 * of the sprite of every glint that is on the screen, moved a little toward the camera. Glints whose sprites do not
 * fit in the rest of the buffer are dropped.
 *
 * Adapted from rac-sac-decomp src/levels/20_gadgebot/EnergyEffect_EmitParticles__FP9PAR_GroupPC27EnergyEffectParticleEmitterPC7MATRIX4i_L20.c.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y; } VEC2;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

/* What the particles of a spiral are made from. */
typedef struct EnergySpiralParticleEmitter {
    float startWidthMin;                    /* 0x00 */
    float startWidthMax;                    /* 0x04 */
    float endWidthMin;                      /* 0x08 */
    float endWidthMax;                      /* 0x0C */
    float startHeightMin;                   /* 0x10 */
    float startHeightMax;                   /* 0x14 */
    float endHeightMin;                     /* 0x18 */
    float endHeightMax;                     /* 0x1C */
    float speed;                            /* 0x20 */
    unsigned int startColor;                /* 0x24 */
    unsigned int endColor;                  /* 0x28 */
    float radius;                           /* 0x2C */
    float height;                           /* 0x30 */
    char pad_34[8];
    float spinMin;                          /* 0x3C */
    float spinMax;                          /* 0x40 */
    int framesMin;                          /* 0x44 */
    int framesMax;                          /* 0x48 */
} EnergySpiralParticleEmitter;

typedef struct EnergySpiralParticle {
    VEC3 pos;                               /* 0x00 */
    const struct MATRIX4 *matrix;           /* 0x0C */
    VEC2 direction;                         /* 0x10 */
    float width;                            /* 0x18 */
    float widthStep;                        /* 0x1C */
    float height;                           /* 0x20 */
    float heightStep;                       /* 0x24 */
    float sinSpin;                          /* 0x28 */
    float cosSpin;                          /* 0x2C */
    unsigned int startColor;                /* 0x30 */
    unsigned int endColor;                  /* 0x34 */
    float blend;                            /* 0x38 */
    float blendStep;                        /* 0x3C */
    float speed;                            /* 0x40 */
    float life;                             /* 0x44 */
    float decay;                            /* 0x48 */
} EnergySpiralParticle;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern EnergySpiralParticle *PAR_Emit__FPiii(int *count, int system, int wanted);

/* A random number below the limit, or zero when there is no range. */
static __inline__ int RandomBelow(int limit)
{
    return limit ? rand() % limit : 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

/* Points v along the angle. */
static __inline__ void SetDirection(VEC2 *v, float angle)
{
    v->x = cosf(angle);
    v->y = sinf(angle);
}

/* Scales v. */
static __inline__ void Scale(VEC2 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
}

void EnergySpiral_EmitParticles__FiPC27EnergySpiralParticleEmitterPC7MATRIX4i(int system, const EnergySpiralParticleEmitter *emitter, const struct MATRIX4 *matrix, int wanted)
{
    while (wanted > 0) {
        int count;
        EnergySpiralParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        EnergySpiralParticle *end;
        EnergySpiralParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            float frames = RandomInt(emitter->framesMin, emitter->framesMax);
            float decay = 1.0f / frames;
            float startSize, endSize, angle, spin;

            p->life = -1.0f;
            p->decay = decay;
            startSize = RandomRange(emitter->startWidthMin, emitter->startWidthMax);
            endSize = RandomRange(emitter->endWidthMin, emitter->endWidthMax);
            p->width = startSize;
            p->widthStep = (endSize - startSize) * decay;
            startSize = RandomRange(emitter->startHeightMin, emitter->startHeightMax);
            endSize = RandomRange(emitter->endHeightMin, emitter->endHeightMax);
            p->height = startSize;
            p->heightStep = (endSize - startSize) * decay;
            p->blend = 0.0f;
            p->blendStep = decay;
            p->startColor = emitter->startColor;
            p->endColor = emitter->endColor;
            angle = RandomUnit() * 2.0f * 3.1415927f;
            SetDirection(&p->direction, angle);
            p->pos.x = p->direction.x * emitter->radius;
            p->pos.y = emitter->height;
            p->pos.z = p->direction.y * emitter->radius;
            Scale(&p->direction, decay);
            p->speed = emitter->speed;
            spin = RandomRange(emitter->spinMin, emitter->spinMax);
            p->cosSpin = cosf(spin);
            p->sinSpin = sinf(spin);
            p->matrix = matrix;
        }
        wanted -= count;
    }
}

/* One corner of a sprite without color, in the layout of the display lists. */
typedef struct PlainVertex {
    unsigned short u, v;                    /* 0x00: in texels */
    short x, y, z;                          /* 0x04 */
} PlainVertex;

static __inline__ void SetPlainVertex(PlainVertex *vertex, int u, int v, int x, int y, int z)
{
    do {
        vertex->u = u;
        vertex->v = v;
        vertex->x = x;
        vertex->y = y;
        vertex->z = z;
    } while (0);
}

typedef struct GlintConfig {
    char pad_00[0x4];
    float size;                             /* 0x04 */
    float pull;                             /* 0x08: how far the sprite is moved toward the camera */
    float decay;                            /* 0x0C */
} GlintConfig;

typedef struct GlintParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GlintConfig *config;              /* 0x10 */
} GlintParticle;

/* Ages the glints of the system for a frame, and writes the sprites that are on the screen.
 * Returns the number of vertices written. */
static int func_L05_0EEE88(PlainVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    PlainVertex *v = vertices;
    PlainVertex *vertexEnd = vertices + vertexCount;
    const DRAW_RenderContext *view = context->render;
    unsigned int width, height;
    float eyeX, eyeY, eyeZ, centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    eyeX = view->view[3][0];
    eyeY = view->view[3][1];
    eyeZ = view->view[3][2];
    centerX = view->front.x;
    centerY = view->front.y;
    centerZ = view->front.z;
    limitX = view->limitX;
    limitY = view->limitY;
    scaleX = view->scaleX;
    scaleY = view->scaleY;
    m00 = view->m[0][0];
    m01 = view->m[0][1];
    m02 = view->m[0][2];
    m03 = view->m[0][3];
    m10 = view->m[1][0];
    m11 = view->m[1][1];
    m12 = view->m[1][2];
    m13 = view->m[1][3];
    m20 = view->m[2][0];
    m21 = view->m[2][1];
    m22 = view->m[2][2];
    m23 = view->m[2][3];
    m30 = view->m[3][0];
    m31 = view->m[3][1];
    m32 = view->m[3][2];
    m33 = view->m[3][3];
    height = context->height;
    width = context->width;
    for (node = group->next; node != group; node = node->next) {
        GlintParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 2) {
            node->count = (vertexEnd - v) / 2;
            if (node->count == 0)
                continue;
        }
        p = (GlintParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const GlintConfig *config = p->config;
            float life = p->life - config->decay;
            float px, py, pz, toEyeX, toEyeY, toEyeZ, distance, half;
            int x0, y0, x1, y1, depth;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            px = p->pos.x;
            py = p->pos.y;
            pz = p->pos.z;
            p->life = life;
            toEyeX = eyeX - px;
            toEyeY = eyeY - py;
            toEyeZ = eyeZ - pz;
            distance = toEyeX * toEyeX + toEyeY * toEyeY + toEyeZ * toEyeZ;
            if (distance > 9.5367432e-7f) {
                float pull = config->pull * (1.0f / sqrtf(distance));

                px += toEyeX * pull;
                py += toEyeY * pull;
                pz += toEyeZ * pull;
            }
            half = config->size;
            do {
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inv, scaled, relX, relY, relZ, screenX, screenY, halfW, halfH, nearX, nearY;

                if (w < 0.1f)
                    goto next;
                inv = 1.0f / w;
                scaled = half * inv;
                relZ = z * inv;
                relX = x * inv;
                relY = y * inv;
                halfW = scaleX * scaled;
                screenX = centerX + relX;
                screenY = centerY + relY;
                halfH = scaleY * scaled;
                x0 = (int)(screenX - halfW);
                y0 = (int)(screenY - halfH);
                x1 = (int)(screenX + halfW);
                y1 = (int)(screenY + halfH);
                depth = (int)(centerZ + relZ);
                nearX = fabsf(relX) - halfW;
                nearY = fabsf(relY) - halfH;
                if (limitX < nearX || limitY < nearY)
                    goto next;
            } while (0);
            SetPlainVertex(&v[0], 0, 0, x0, y0, depth);
            SetPlainVertex(&v[1], width, height, x1, y1, depth);
            v += 2;
next:
            p++;
        } while (p != end);
        node->count = end - ((GlintParticle *)node->data + node->first);
    }
    return v - vertices;
}
