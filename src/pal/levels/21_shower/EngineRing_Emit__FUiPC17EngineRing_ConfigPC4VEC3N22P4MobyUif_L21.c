/* EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3N22P4MobyUif -- 2548 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits one engine ring particle. The second function moves the rings along their
 * axis and draws each one as a card, with its first and last corner stored twice to
 * join its strip to the neighbours. The third function ages the sparks of another
 * system, bounces them off the floor and writes a sprite of two corners for each one
 * that is on the screen. Both return the number of vertices written.
 *
 * As in the retail code, the second function stores the far end of the axis and the cross
 * product of the direction and the side on the stack, where nothing reads them back.
 *
 * Adapted from rac-sac-decomp src/levels/shared/EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3N22P4MobyUif_L01.c
 * and src/levels/shared/EmitParticles__FiPC25XPAR_SparkParticleEmitteriff.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct EngineRing_Config {
    float distance;                         /* 0x00 */
    float endSize;                          /* 0x04 */
    float startSize;                        /* 0x08 */
    float step;                             /* 0x0C */
    float fadeStart;                        /* 0x10 */
    float curve[4];                         /* 0x14 */
} EngineRing_Config;

typedef struct EngineRing {
    Moby *moby;                             /* 0x00 */
    const VEC3 *origin;                     /* 0x04 */
    const VEC3 *direction;                  /* 0x08 */
    const VEC3 *side;                       /* 0x0C */
    float time;                             /* 0x10 */
    unsigned int color;                     /* 0x14 */
    const EngineRing_Config *config;        /* 0x18 */
} EngineRing;

/* One block of a particle group; the group itself is the list head. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

typedef struct RingVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} RingVertex;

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
    unsigned int corner;                    /* 0x04, the size of the texture: width, then height */
} PAR_UpdateAndTesselateContext;

/* A spark of the second particle system. */
typedef struct Spark {
    float time;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    float floorY;                           /* 0x28 */
} Spark;

typedef struct SpriteVertex {
    unsigned int st;                        /* 0x00 */
    unsigned int rgba;                      /* 0x04 */
    short x;                                /* 0x08 */
    short y;                                /* 0x0A */
    short z;                                /* 0x0C */
} __attribute__((aligned(4))) SpriteVertex;

extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

void EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3N22P4MobyUif(unsigned int system,
    const EngineRing_Config *config, const VEC3 *origin, const VEC3 *direction, const VEC3 *side,
    Moby *moby, unsigned int color, float time)
{
    int count;
    EngineRing *rings = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        EngineRing *ring = rings;
        EngineRing *end = rings + count;

        while (ring != end) {
            ring->moby = moby;
            ring->origin = origin;
            ring->direction = direction;
            ring->side = side;
            ring->color = color;
            ring->time = time;
            ring->config = config;
            ring++;
        }
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *b, float scale, const VEC3 *a)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void LerpVec(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

/* Cubic interpolation between the two middle values. */
static __inline__ float Cubic(float a, float b, float c, float d, float t)
{
    float t2 = t * t;
    float p = d - c - a + b;

    return p * t2 * t + (a - b - p) * t2 + (c - a) * t + b;
}

static __inline__ void PutVertex(RingVertex *v, unsigned int st, unsigned int rgba, float x, float y, float z)
{
    v->st = st;
    v->rgba = rgba;
    v->pos.x = x;
    v->pos.y = y;
    v->pos.z = z;
}

/* Moves the rings along their axis and draws each one as a card. */
static int func_L21_1653B0(void *vertices, int maxVertices, const PAR_Group *group,
    const struct PAR_UpdateAndTesselateContext *context)
{
    RingVertex *v = (RingVertex *)vertices;
    RingVertex *end = v + maxVertices;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        int space = end - v;
        EngineRing *first;
        EngineRing *last;
        EngineRing *p;

        if (space < block->count * 6) {
            block->count = space / 6;
            if (block->count == 0) {
                continue;
            }
        }
        first = (EngineRing *)block->data + block->first;
        last = first + block->count;
        p = first;
        do {
            VEC3 far;
            VEC3 center;
            VEC3 up;
            const EngineRing_Config *config;
            unsigned int color;
            float size;

            if (!(p->moby->flags & 1)) {
                *p = *--last;
                continue;
            }
            if (p->time >= 1.0f) {
                if (p == first) {
                    first++;
                    p++;
                    continue;
                }
                *p = *--last;
                continue;
            }
            /* The rings travel backwards along their axis. */
            AddScaled(&far, p->direction, -p->config->distance, p->origin);
            LerpVec(&center, p->origin, &far, p->time);
            config = p->config;
            size = Lerp(config->startSize, config->endSize,
                Cubic(config->curve[0], config->curve[1], config->curve[2], config->curve[3], p->time));
            color = p->color;
            if (p->time > config->fadeStart) {
                float fade = (p->time - config->fadeStart) / (1.0f - config->fadeStart);

                color = (p->color & 0xFFFFFF) | ((int)Lerp((color >> 24) & 0xFF, 0.0f, fade) << 24);
            }
            Cross(&up, p->direction, p->side);
            {
                float x = center.x;
                float y = center.y;
                float z = center.z;
                float upX = up.x * size;
                float upY = up.y * size;
                float upZ = up.z * size;
                float sideX = p->side->x * size;
                float sideY = p->side->y * size;
                float sideZ = p->side->z * size;
                float x0 = x - sideX - upX;
                float y0 = y - sideY - upY;
                float z0 = z - sideZ - upZ;
                float x1 = x - sideX + upX;
                float y1 = y - sideY + upY;
                float z1 = z - sideZ + upZ;
                float x2 = x + sideX - upX;
                float y2 = y + sideY - upY;
                float z2 = z + sideZ - upZ;
                float x3 = x + sideX + upX;
                float y3 = y + sideY + upY;
                float z3 = z + sideZ + upZ;

                /* Two triangles as a strip, with the first and last corner doubled. */
                do {
                    do {
                        PutVertex(&v[0], 0, color, x0, y0, z0);
                    } while (0);
                    do {
                        PutVertex(&v[1], 0, color, x0, y0, z0);
                    } while (0);
                    do {
                        PutVertex(&v[2], 0x80000000, color, x1, y1, z1);
                    } while (0);
                    do {
                        PutVertex(&v[3], 0x8000, color, x2, y2, z2);
                    } while (0);
                    do {
                        PutVertex(&v[4], 0x80008000, color, x3, y3, z3);
                    } while (0);
                    do {
                        PutVertex(&v[5], 0x80008000, color, x3, y3, z3);
                    } while (0);
                } while (0);
            }
            p->time += p->config->step;
            if (p->time > 1.0f) {
                p->time = 1.0f;
            }
            v += 6;
            p++;
        } while (p != last);
        block->count = last - first;
        block->first = first - (EngineRing *)block->data;
    }
    return v - (RingVertex *)vertices;
}

/* Ages the sparks of a group, bounces them off the floor and writes a sprite for each one on the screen. */
static int func_L21_165868(void *vertices, int maxVertices, const PAR_Group *group,
    const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *v = (SpriteVertex *)vertices;
    SpriteVertex *end = v + maxVertices;
    unsigned int corner = context->corner;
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
        Spark *first;
        Spark *last;
        Spark *p;

        if (room < block->count * 2) {
            block->count = room / 2;
            if (block->count == 0) {
                continue;
            }
        }
        first = (Spark *)block->data + block->first;
        last = first + block->count;
        p = first;
        do {
            float time = p->time + 1.0f / 25.0f;
            float t = 1.0f - time * p->rate;

            if (t < 0.0f) {
                if (p == first) {
                    first++;
                } else {
                    *p = *--last;
                    continue;
                }
            } else {
                float speedX = p->vel.x;
                float speedY = p->vel.y - 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
                float speedZ = p->vel.z;
                float x = p->pos.x + speedX;
                float y = p->pos.y + speedY;
                float z = p->pos.z + speedZ;
                float size;
                float sx, sy, sz, w, inv, dx, dy, dz, scaled, halfX, halfY, screenX, screenY, screenZ;
                float edgeX, edgeY;
                int x0, y0, x1, y1, depth;

                p->time = time;
                if (y < p->floorY) {
                    speedX *= 0.9f;
                    speedZ *= 0.9f;
                    speedY *= -0.75f;
                    y = p->floorY * 2.0f - y;
                    p->vel.x = speedX;
                    p->vel.z = speedZ;
                }
                p->vel.y = speedY;
                p->pos.x = x;
                p->pos.y = y;
                p->pos.z = z;
                size = p->size;
                /* Skip the spark when it is behind the camera or its sprite is off the screen. */
                do {
                    sx = x * m00 + y * m10 + z * m20 + m30;
                    sy = x * m01 + y * m11 + z * m21 + m31;
                    sz = x * m02 + y * m12 + z * m22 + m32;
                    w = x * m03 + y * m13 + z * m23 + m33;
                    if (w < 0.1f) goto next;
                    inv = 1.0f / w;
                    dx = sx * inv;
                    dy = sy * inv;
                    dz = sz * inv;
                    scaled = size * inv;
                    halfX = scaleX * scaled;
                    halfY = scaleY * scaled;
                    screenX = centerX + dx;
                    screenY = centerY + dy;
                    screenZ = centerZ + dz;
                    edgeX = fabsf(dx) - halfX;
                    edgeY = fabsf(dy) - halfY;
                    x0 = screenX - halfX;
                    y0 = screenY - halfY;
                    x1 = screenX + halfX;
                    y1 = screenY + halfY;
                    depth = screenZ;
                    if (limitX < edgeX || limitY < edgeY) goto next;
                } while (0);
                {
                    unsigned int color = p->color | ((int)(t * 255.9f) << 24);

                    do {
                        SpriteVertex *out = &v[0];

                        out->st = 0;
                        out->x = x0;
                        out->y = y0;
                        out->z = depth;
                        out->rgba = color;
                    } while (0);
                    do {
                        SpriteVertex *out = &v[1];

                        out->st = corner;
                        out->rgba = color;
                        out->x = x1;
                        out->y = y1;
                        out->z = depth;
                    } while (0);
                    v += 2;
                }
            }
        next:
            p++;
        } while (p != last);
        block->count = last - first;
        block->first = first - (Spark *)block->data;
    }
    return v - (SpriteVertex *)vertices;
}
