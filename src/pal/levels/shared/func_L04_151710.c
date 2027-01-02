/* func_L04_151710 -- 1172 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Update and drawing of the circle particles: drops the circles whose time is over, blends the
 * color of the others at the start and at the end of their life, lifts them off the surface and
 * writes one triangle fan for each.
 */

typedef struct { float x, y, z; } VEC3;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

typedef struct CircleConfig {
    char pad_00[0x18];
    unsigned int segments;                  /* 0x18 */
    unsigned int startColor;                /* 0x1C */
    char pad_20[4];
    unsigned int color;                     /* 0x24 */
    char pad_28[4];
    unsigned int endColor;                  /* 0x2C */
    float lift;                             /* 0x30 */
} CircleConfig;

typedef struct CircleParticle {
    float time;                             /* 0x00 */
    float startRadius;                      /* 0x04 */
    float endRadius;                        /* 0x08 */
    float stepCos;                          /* 0x0C */
    float stepSin;                          /* 0x10 */
    float fadeOut;                          /* 0x14 */
    float fadeIn;                           /* 0x18 */
    float life;                             /* 0x1C */
    const CircleConfig *config;             /* 0x20 */
    const VEC3 *pos;                        /* 0x24 */
    const VEC3 *right;                      /* 0x28 */
    const VEC3 *up;                         /* 0x2C */
} CircleParticle;

typedef struct CircleVertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
} CircleVertex;

extern unsigned int MU_LerpColor__FUiUif(unsigned int a, unsigned int b, float t);

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float SmoothStep(const float *from, const float *to, float t)
{
    float squared;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    squared = t * t;
    return (*to - *from) * (squared * -2.0f * t + squared * 3.0f) + *from;
}

static __inline__ void SetVertex(CircleVertex *vertex, float u, float v, unsigned int color, const VEC3 *pos)
{
    vertex->u = u;
    vertex->v = v;
    vertex->color = color;
    vertex->pos.x = pos->x;
    vertex->pos.y = pos->y;
    vertex->pos.z = pos->z;
}

/* Fills the triangle fans of all circles and drops the circles whose time is over. */
int func_L04_151710(CircleVertex *vertices, unsigned int maxVertices, PAR_Group *group)
{
#define PUT_VERTEX(vertex, U, V, COLOR, POS)            \
    do {                                                \
        SetVertex((vertex), (U), (V), (COLOR), &(POS)); \
    } while (0)

    CircleVertex *vertex = vertices;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        CircleParticle *p = (CircleParticle *)block->data + block->first;
        CircleParticle *end = p + block->count;

        do {
            const CircleConfig *config;
            const VEC3 *right;
            const VEC3 *up;
            unsigned int color;
            unsigned int used;
            unsigned int i;
            float radius, cosine, sine;
            VEC3 normal;
            VEC3 center;

            if (p->time >= p->life) {
                end--;
                *p = *end;
                continue;
            }
            config = p->config;
            p->time += 1.0f / 25.0f;
            used = vertex - vertices + 1;
            if (config->segments + used >= maxVertices) {
                continue;
            }
            right = p->right;
            up = p->up;
            Cross(&normal, up, right);
            color = config->color;
            if (p->time <= p->fadeIn) {
                color = MU_LerpColor__FUiUif(config->startColor, color, p->time / p->fadeIn);
            } else if (p->time >= p->life - p->fadeOut) {
                float left = p->life - p->time;

                color = MU_LerpColor__FUiUif(color, config->endColor, left / p->fadeOut);
            }
            radius = SmoothStep(&p->startRadius, &p->endRadius, p->time / p->life);
            AddScaled(&center, p->pos, &normal, config->lift);
            PUT_VERTEX(vertex, 0.5f, 0.5f, color, center);
            vertex++;
            cosine = 1.0f;
            sine = 0.0f;
            for (i = 0; i < config->segments + 1; i++) {
                float x = cosine * p->stepCos - sine * p->stepSin;
                float y = sine * p->stepCos + cosine * p->stepSin;
                float u, v;
                VEC3 pos;

                cosine = x;
                sine = y;
                AddScaled(&pos, &center, right, x * radius);
                AddScaled(&pos, &pos, up, y * radius);
                u = x * 0.5f + 0.5f;
                v = y * 0.5f + 0.5f;
                PUT_VERTEX(vertex, u, v, color, pos);
                vertex++;
            }
            p++;
        } while (p != end);
        block->count = end - ((CircleParticle *)block->data + block->first);
    }
    return vertex - vertices;
}
