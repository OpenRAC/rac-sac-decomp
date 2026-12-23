/* func_L20_0F0970 -- 1268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an active moby is free or held by somebody else than the
 * given one. The renderer that follows it draws discs that grow with time.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} MobyClass;

typedef struct {
    char pad_00[0x10];
    MobyClass *info;            /* 0x10 */
} MobyType;

typedef struct {
    void *holder;               /* 0x00 */
} HoldState;

typedef struct {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    HoldState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct {
    char pad_00[0x18];
    unsigned int segments;      /* 0x18 */
    unsigned int startColor;    /* 0x1C */
    char pad_20[4];
    unsigned int color;         /* 0x24 */
    char pad_28[4];
    unsigned int endColor;      /* 0x2C */
    float lift;                 /* 0x30 */
} DiscConfig;

typedef struct {
    float time;                 /* 0x00 */
    float startRadius;          /* 0x04 */
    float endRadius;            /* 0x08 */
    float stepCosine;           /* 0x0C */
    float stepSine;             /* 0x10 */
    float fadeOut;              /* 0x14 */
    float fadeIn;               /* 0x18 */
    float life;                 /* 0x1C */
    const DiscConfig *config;   /* 0x20 */
    const VEC3 *pos;            /* 0x24 */
    const VEC3 *axisX;          /* 0x28 */
    const VEC3 *axisY;          /* 0x2C */
} DiscParticle;

typedef struct PAR_Block {
    struct PAR_Block *prev;     /* 0x00 */
    struct PAR_Block *next;     /* 0x04 */
    void *parts;                /* 0x08 */
    unsigned short first;       /* 0x0C */
    unsigned short count;       /* 0x0E */
} PAR_Block;

typedef struct {
    float u, v;                 /* 0x00 */
    unsigned int color;         /* 0x08 */
    VEC3 pos;                   /* 0x0C */
} DiscVertex;

extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ HoldState *GetHoldState(Moby *moby)
{
    HoldState *state = 0;

    if (moby->type->info->flags & 0x8000) {
        state = moby->state;
    }
    return state;
}

int func_L20_0F0970(Moby *moby, void *holder)
{
    void *current;

    if ((moby->flags & 0x2F) != 1) {
        return 0;
    }
    current = GetHoldState(moby)->holder;
    if (holder != 0 && current != 0 && current == holder) {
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

static __inline__ void SetVertex(DiscVertex *vertex, float u, float v, unsigned int color, const VEC3 *pos)
{
    vertex->u = u;
    vertex->v = v;
    vertex->color = color;
    vertex->pos.x = pos->x;
    vertex->pos.y = pos->y;
    vertex->pos.z = pos->z;
}

#define PUT_VERTEX(vertex, U, V, COLOR, POS) do { \
    SetVertex((vertex), (U), (V), (COLOR), &(POS)); \
} while (0)

/* Fills the triangle fans of all discs and drops the discs whose time is over. */
static int DrawDiscs(DiscVertex *vertices, unsigned int maxVertices, PAR_Block *group)
{
    DiscVertex *vertex = vertices;
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        DiscParticle *p = (DiscParticle *)block->parts + block->first;
        DiscParticle *end = p + block->count;

        do {
            const DiscConfig *config;
            const VEC3 *axisX;
            const VEC3 *axisY;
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
            p->time += 1.0f / 30.0f;
            used = vertex - vertices + 1;
            if (config->segments + used >= maxVertices) {
                continue;
            }
            axisX = p->axisX;
            axisY = p->axisY;
            Cross(&normal, axisY, axisX);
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
                float x = cosine * p->stepCosine - sine * p->stepSine;
                float y = sine * p->stepCosine + cosine * p->stepSine;
                float u, v;
                VEC3 pos;

                cosine = x;
                sine = y;
                AddScaled(&pos, &center, axisX, x * radius);
                AddScaled(&pos, &pos, axisY, y * radius);
                u = x * 0.5f + 0.5f;
                v = y * 0.5f + 0.5f;
                PUT_VERTEX(vertex, u, v, color, pos);
                vertex++;
            }
            p++;
        } while (p != end);
        block->count = end - ((DiscParticle *)block->parts + block->first);
    }
    return vertex - vertices;
}
