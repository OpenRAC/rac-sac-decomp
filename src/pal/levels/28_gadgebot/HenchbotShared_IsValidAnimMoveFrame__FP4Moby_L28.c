/* HenchbotShared_IsValidAnimMoveFrame__FP4Moby -- 1300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells whether the henchbot may move at the current moment of its animation:
 * always, except outside the stepping part of animation 3. The renderer of the
 * growing circle particles, which has no name of its own, follows it.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CircleConfig {
    char pad_00[0x18];
    unsigned int sides;                     /* 0x18 */
    unsigned int colorStart;                /* 0x1C */
    char pad_20[0x4];
    unsigned int color;                     /* 0x24 */
    char pad_28[0x4];
    unsigned int colorEnd;                  /* 0x2C */
    float height;                           /* 0x30 */
} CircleConfig;

typedef struct CircleParticle {
    float time;                             /* 0x00 */
    float radiusStart;                      /* 0x04 */
    float radiusEnd;                        /* 0x08 */
    float cosine;                           /* 0x0C */
    float sine;                             /* 0x10 */
    float fadeOut;                          /* 0x14 */
    float fadeIn;                           /* 0x18 */
    float duration;                         /* 0x1C */
    const CircleConfig *config;             /* 0x20 */
    const VEC3 *center;                     /* 0x24 */
    const VEC3 *right;                      /* 0x28 */
    const VEC3 *up;                         /* 0x2C */
} CircleParticle;

typedef struct CircleVertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
} CircleVertex;

typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    CircleParticle *data;                   /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
} PAR_Group;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float amount);

int HenchbotShared_IsValidAnimMoveFrame__FP4Moby(Moby *moby)
{
    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 3) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if (time < 5.0f / 30.0f || time > 17.0f / 30.0f)
            return 0;
    }
    return 1;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* out = base + dir * amount */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float amount)
{
    out->x = base->x + dir->x * amount;
    out->y = base->y + dir->y * amount;
    out->z = base->z + dir->z * amount;
}

/* The radius grows or shrinks along an S curve over the life of the circle. */
static __inline__ float Radius(const CircleParticle *p)
{
    float amount = p->time / p->duration;
    float square;

    if (amount <= 0.0001f)
        return p->radiusStart;
    if (amount >= 0.999f)
        return p->radiusEnd;
    square = amount * amount;
    return (p->radiusEnd - p->radiusStart) * (square * -2.0f * amount + square * 3.0f) + p->radiusStart;
}

#define SET_VERTEX(vertex, tu, tv, tint, point) \
    do {                                        \
        (vertex)->u = (tu);                     \
        (vertex)->v = (tv);                     \
        (vertex)->color = (tint);               \
        (vertex)->pos.x = (point)->x;           \
        (vertex)->pos.y = (point)->y;           \
        (vertex)->pos.z = (point)->z;           \
    } while (0)

static __inline__ void PutVertex(CircleVertex *vertex, float u, float v, unsigned int color, const VEC3 *pos)
{
    SET_VERTEX(vertex, u, v, color, pos);
}

/* Ages the circles and draws each one as a fan around its centre; returns the number of vertices. */
static int DrawCircles(CircleVertex *vertices, unsigned int maxVertices, PAR_Group *group)
{
    CircleVertex *vertex = vertices;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        CircleParticle *p = block->data + block->first;
        CircleParticle *end = p + block->count;

        do {
            const CircleConfig *config;
            unsigned int count;

            if (p->time >= p->duration) {
                end--;
                *p = *end;
                continue;
            }
            p->time += 1.0f / 25.0f;
            config = p->config;
            count = vertex - vertices + 1;
            if (config->sides + count < maxVertices) {
                const VEC3 *right = p->right;
                const VEC3 *up = p->up;
                VEC3 normal, center, pos;
                unsigned int color;
                float radius;
                float cosine, sine;
                unsigned int i;

                Cross(&normal, up, right);
                color = config->color;
                if (p->time <= p->fadeIn) {
                    color = MU_LerpColor__FUiUif(config->colorStart, color, p->time / p->fadeIn);
                } else if (p->time >= p->duration - p->fadeOut) {
                    float left = p->duration - p->time;

                    color = MU_LerpColor__FUiUif(color, config->colorEnd, left / p->fadeOut);
                }
                radius = Radius(p);
                AddScaled(&center, p->center, &normal, config->height);
                PutVertex(vertex, 0.5f, 0.5f, color, &center);
                vertex++;
                cosine = 1.0f;
                sine = 0.0f;
                for (i = 0; i < config->sides + 1; i++) {
                    float x = cosine * p->cosine - sine * p->sine;
                    float y = sine * p->cosine + cosine * p->sine;

                    cosine = x;
                    sine = y;
                    AddScaled(&pos, &center, right, x * radius);
                    AddScaled(&pos, &pos, up, y * radius);
                    PutVertex(vertex, x * 0.5f + 0.5f, y * 0.5f + 0.5f, color, &pos);
                    vertex++;
                }
                p++;
            }
        } while (p != end);
        block->count = end - (block->data + block->first);
    }
    return vertex - vertices;
}
