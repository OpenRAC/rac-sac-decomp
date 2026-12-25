/* EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3N22P4MobyUif -- 1404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one engine ring particle. The unit also holds the particle system of the
 * rings: func_L01_144008 moves them along their axis, draws each one as a card
 * and returns the number of vertices written. The first and the last corner of each
 * card are stored twice, to join its strip to the neighbours.
 *
 * Adapted from rac-sac-decomp src/levels/shared/TeleporterRing_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext.c.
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

struct PAR_UpdateAndTesselateContext;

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

#define PUT_VERTEX(v, s, color, px, py, pz) \
    do { \
        PutVertex(v, s, color, px, py, pz); \
    } while (0)

/* Two triangles as a strip, with the first and last corner doubled to join it to its neighbours. */
#define PUT_CARD(v, color, a, b, c, d) \
    do { \
        PUT_VERTEX(&(v)[0], 0, color, x##a, y##a, z##a); \
        PUT_VERTEX(&(v)[1], 0, color, x##a, y##a, z##a); \
        PUT_VERTEX(&(v)[2], 0x80000000, color, x##b, y##b, z##b); \
        PUT_VERTEX(&(v)[3], 0x8000, color, x##c, y##c, z##c); \
        PUT_VERTEX(&(v)[4], 0x80008000, color, x##d, y##d, z##d); \
        PUT_VERTEX(&(v)[5], 0x80008000, color, x##d, y##d, z##d); \
    } while (0)

int func_L01_144008(void *vertices, int maxVertices, const PAR_Group *group,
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

                PUT_CARD(v, color, 0, 1, 2, 3);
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
