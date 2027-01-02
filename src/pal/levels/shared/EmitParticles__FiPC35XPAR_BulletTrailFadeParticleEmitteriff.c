/* EmitParticles__FiPC35XPAR_BulletTrailFadeParticleEmitteriff -- 2336 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the fading pieces of a bullet trail, spread in equal steps along the last
 * move of the bullet.
 * The second function moves and ages the glows of a group and writes a clear edged
 * diamond for each one that is on the screen and not too large; it shows the part of
 * the frame that lies behind it. The first corner is written twice at both ends, to
 * separate the strip from its neighbours.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct XPAR_BulletTrailFadeParticleEmitter {
    VEC3 position;                          /* 0x00 */
    VEC3 previous;                          /* 0x0C */
    VEC3 direction;                         /* 0x18 */
    float speed;                            /* 0x24 */
    float width0;                           /* 0x28 */
    float fadeStart;                        /* 0x2C */
    float length;                           /* 0x30 */
    unsigned int color;                     /* 0x34 */
    int frames;                             /* 0x38 */
    float width1;                           /* 0x3C */
    float offset;                           /* 0x40 */
} XPAR_BulletTrailFadeParticleEmitter;

typedef struct BulletTrailFade {
    float life;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 tail;                              /* 0x14, from the head to the end of the piece */
    float alpha;                            /* 0x20 */
    unsigned int color;                     /* 0x24 */
    float width;                            /* 0x28 */
    int frames;                             /* 0x2C */
    float widthStep;                        /* 0x30 */
    float offsetStep;                       /* 0x34 */
} BulletTrailFade;

typedef struct GlowParticle {
    float size;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 vel;                               /* 0x10, per second */
    float shiftX, shiftY;                   /* 0x1C, of the image at the middle */
} GlowParticle;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

/* The view of the frame: the projection matrix, then the screen. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    VEC3 center;                            /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
} PAR_UpdateAndTesselateContext;

typedef struct SpriteVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    short x, y, z;                          /* 0x08 */
} __attribute__((aligned(4))) SpriteVertex;

extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float amount, const VEC3 *v)
{
    out->x = amount * v->x;
    out->y = amount * v->y;
    out->z = amount * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float amount)
{
    out->x = a->x + b->x * amount;
    out->y = a->y + b->y * amount;
    out->z = a->z + b->z * amount;
}

static __inline__ void PutVertex(SpriteVertex *v, unsigned int st, unsigned int rgba, int x, int y, int z)
{
    v->st = st;
    v->rgba = rgba;
    v->x = x;
    v->y = y;
    v->z = z;
}

void EmitParticles__FiPC35XPAR_BulletTrailFadeParticleEmitteriff(int system,
    const XPAR_BulletTrailFadeParticleEmitter *e, int wanted, float age, float step)
{
    VEC3 tail;
    VEC3 move;
    VEC3 start;
    VEC3 pos;
    VEC3 moveStep;
    float length = e->length;
    float width = e->width0;
    float offset = e->offset;
    unsigned int color = e->color;
    int frames = e->frames + 1;
    float duration, rate, life, lifeStep;
    float ratio, fadeLength, alpha;
    float frameCount, perFrame, offsetStep, widthStep;

    Scale(&tail, -length, &e->direction);
    Subtract(&move, &e->position, &e->previous);
    Subtract(&start, &e->position, &tail);
    AddScaled(&pos, &start, &move, age);
    AddScaled(&pos, &pos, &e->direction, offset);
    duration = length / e->speed;
    rate = 1.0f / duration;
    life = 1.0f - age * rate;
    lifeStep = step * rate;
    ratio = offset / length;
    fadeLength = length - e->fadeStart;
    alpha = length / fadeLength * 255.9f;
    frameCount = e->frames;
    perFrame = 1.0f / frameCount;
    offsetStep = ratio * perFrame;
    widthStep = (e->width1 - width) * perFrame;
    Scale(&moveStep, step, &move);
    while (wanted > 0) {
        int count;
        BulletTrailFade *pieces = (BulletTrailFade *)PAR_Emit__FPiii(&count, system, wanted);
        BulletTrailFade *p;
        BulletTrailFade *end;

        if (count == 0) {
            break;
        }
        p = pieces;
        end = pieces + count;
        do {
            p->pos = pos;
            p->tail = tail;
            p->life = life;
            p->rate = rate;
            p->alpha = alpha;
            p->color = color;
            p->width = width;
            p->frames = frames;
            p->widthStep = widthStep;
            p->offsetStep = offsetStep;
            life -= lifeStep;
            Add(&pos, &pos, &moveStep);
            p++;
        } while (p != end);
        wanted -= count;
    }
}

#define PUT_VERTEX(v, st, color, x, y, z) \
    do { \
        PutVertex(v, st, color, x, y, z); \
    } while (0)

/* Projects a glow; skips it when it is behind the camera or off the screen. */
#define PROJECT_GLOW(x, y, z, radius) \
    do { \
        sx = x * m00 + y * m10 + z * m20 + m30; \
        sy = x * m01 + y * m11 + z * m21 + m31; \
        sz = x * m02 + y * m12 + z * m22 + m32; \
        w = x * m03 + y * m13 + z * m23 + m33; \
        if (w < 0.1f) goto next; \
        inv = 1.0f / w; \
        dx = sx * inv; \
        dy = sy * inv; \
        dz = sz * inv; \
        scaled = radius * inv; \
        halfX = scaleX * scaled; \
        halfY = scaleY * scaled; \
        screenX = centerX + dx; \
        screenY = centerY + dy; \
        depth = centerZ + dz; \
        half = halfY; \
        edgeX = fabsf(dx) - halfX; \
        edgeY = fabsf(dy) - halfY; \
        if (limitX < edgeX || limitY < edgeY) goto next; \
    } while (0)

/* Finds the part of the frame, as texture coordinates around (128, 64), that lies behind a glow. */
#define MAP_TO_FRAME(x, y, size) \
    do { \
        s = x * (128.0f / 480.0f) + 128.0f; \
        reach = size; \
        t = y * (64.0f / 272.0f) + 64.0f; \
        reachS = (unsigned short)reach * (128.0f / 480.0f); \
        reachT = (unsigned short)reach * (64.0f / 272.0f); \
    } while (0)

int func_L03_16F2C0(void *vertices, int maxVertices, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *v = (SpriteVertex *)vertices;
    SpriteVertex *end = v + maxVertices;
    const DRAW_RenderContext *render = context->render;
    float centerX = render->center.x;
    float centerY = render->center.y;
    float centerZ = render->center.z;
    float limitX = render->limitX;
    float limitY = render->limitY;
    float scaleX = render->scaleX;
    float scaleY = render->scaleY;
    float m00 = render->m[0][0];
    float m01 = render->m[0][1];
    float m02 = render->m[0][2];
    float m03 = render->m[0][3];
    float m10 = render->m[1][0];
    float m11 = render->m[1][1];
    float m12 = render->m[1][2];
    float m13 = render->m[1][3];
    float m20 = render->m[2][0];
    float m21 = render->m[2][1];
    float m22 = render->m[2][2];
    float m23 = render->m[2][3];
    float m30 = render->m[3][0];
    float m31 = render->m[3][1];
    float m32 = render->m[3][2];
    float m33 = render->m[3][3];
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        int room = end - v;
        GlowParticle *first;
        GlowParticle *p;
        GlowParticle *last;

        if (room < block->count * 7) {
            block->count = room / 7;
            if (block->count == 0) {
                continue;
            }
        }
        first = (GlowParticle *)block->data + block->first;
        last = first + block->count;
        p = first;
        do {
            float oldSize = p->size;

            if (oldSize < 0.0f) {
                if (p == first) {
                    first++;
                } else {
                    *p = *--last;
                    continue;
                }
            } else {
                float x = p->pos.x + p->vel.x * (1.0f / 25.0f);
                float y = p->pos.y + p->vel.y * (1.0f / 25.0f);
                float z = p->pos.z + p->vel.z * (1.0f / 25.0f);
                float radius = oldSize - 1.0f / 100.0f;
                float sx, sy, sz, w, inv, dx, dy, dz, scaled, halfX, halfY, edgeX, edgeY;
                int screenX, screenY, depth, half;
                float size;

                p->pos.x = x;
                p->pos.y = y;
                p->pos.z = z;
                p->size = radius;
                PROJECT_GLOW(x, y, z, radius);
                size = half * 1.41f + 0.01f;
                if (size < 85.0f) {
                    float percent = size * 0.01f;
                    float shiftX = percent * p->shiftX;
                    float shiftY = percent * p->shiftY;
                    unsigned int clear = 0xFFFFFF;
                    unsigned int color = ((unsigned int)(size * 3.0f) << 24) | 0xFFFFFF;
                    unsigned short s, t, reachS, reachT;
                    int reach;

                    MAP_TO_FRAME(screenX, screenY, size);
                    PUT_VERTEX(&v[0], s | ((t - reachT) << 16), clear, screenX, screenY - reach, depth);
                    PUT_VERTEX(&v[1], s | ((t - reachT) << 16), clear, screenX, screenY - reach, depth);
                    PUT_VERTEX(&v[2], (s + reachS) | ((t + reachT) << 16), clear, reach + screenX, reach + screenY, depth);
                    PUT_VERTEX(&v[3], (s + (unsigned short)(int)shiftX) | ((t + (unsigned short)(int)shiftY) << 16), color, screenX, screenY, depth);
                    PUT_VERTEX(&v[4], (s - reachS) | ((t + reachT) << 16), clear, screenX - reach, reach + screenY, depth);
                    PUT_VERTEX(&v[5], s | ((t - reachT) << 16), clear, screenX, screenY - reach, depth);
                    PUT_VERTEX(&v[6], s | ((t - reachT) << 16), clear, screenX, screenY - reach, depth);
                    v += 7;
                }
            }
        next:
            p++;
        } while (p != last);
        block->count = last - first;
        block->first = first - (GlowParticle *)block->data;
    }
    return v - (SpriteVertex *)vertices;
}
