/* HighStakesCard_DrawOn__FP4Moby19HighStakesCardTypes -- 3656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a lit holographic card: a bright scan line running down its face, a ray
 * from the projector to a random point, now and then a fan of rays to the scan
 * line, then the slightly shaking face itself and its dark back. The game adds an
 * inset of zero to the texture edges of the face, and its loop over the random
 * rays runs only once.
 *
 * Adapted from rac-sac-decomp src/levels/15_highstakes/Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf_L15.c.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct Vertex {
    float u;                                /* 0x00 */
    float v;                                /* 0x04 */
    unsigned int color;                     /* 0x08 */
    float x;                                /* 0x0C */
    float y;                                /* 0x10 */
    float z;                                /* 0x14 */
} Vertex;

typedef struct CardFace {
    int atlas;                              /* 0x00 */
    float u;                                /* 0x04 */
    float v;                                /* 0x08 */
} CardFace;

typedef struct HighStakesCardState {
    float scan;                             /* 0x00 */
    unsigned char fanActive;                /* 0x04 */
    char pad_05[7];
    VEC3 projector;                         /* 0x0C */
    char pad_18[8];
    float scanSpeed;                        /* 0x20 */
} HighStakesCardState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    HighStakesCardState *state;             /* 0x58 */
} Moby;

#define CARD_WIDTH (1.0f / 3.0f)
#define CARD_HEIGHT 0.453125f
#define RANDOM_RAYS 1
#define FAN_RAYS 60
#define RAND_UNIT() ((float)rand() * (1.0f / 2147483648.0f))

extern const CardFace D_L15_00298388[];
extern unsigned int g_HSCard_texAtlas[];
extern unsigned int g_HSCard_backMat;
extern int rand(void);
extern Vertex *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern void DRAW_PushMesh__FiUii(int numVerts, unsigned int material, int numIndices);

static __inline__ float RandUpTo(float max)
{
    return RAND_UNIT() * max;
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + RAND_UNIT() * range;
}

static __inline__ int RandInt(int count)
{
    return rand() % count;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* out = a + b * s */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* out = a - b * s */
static __inline__ void SubScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x - b->x * s;
    out->y = a->y - b->y * s;
    out->z = a->z - b->z * s;
}

#define PUT_VERTEX(vert, tu, tv, col, point) \
    do {                                     \
        Vertex *out = (vert);                \
        out->u = (tu);                       \
        out->v = (tv);                       \
        out->color = (col);                  \
        out->x = (point).x;                  \
        out->y = (point).y;                  \
        out->z = (point).z;                  \
    } while (0)

/* Appends a strip a, b, c, d with its first and last corner doubled. */
#define PUT_QUAD(verts, a, b, c, d, u0, v0, u1, v1, top, bottom) \
    PUT_VERTEX(&(verts)[0], u0, v0, top, a);                     \
    PUT_VERTEX(&(verts)[1], u0, v0, top, a);                     \
    PUT_VERTEX(&(verts)[2], u1, v0, top, b);                     \
    PUT_VERTEX(&(verts)[3], u0, v1, bottom, c);                  \
    PUT_VERTEX(&(verts)[4], u1, v1, bottom, d);                  \
    PUT_VERTEX(&(verts)[5], u1, v1, bottom, d);                  \
    (verts) += 6

/* Draws the bright line across the card at the given height below its top. */
static __inline__ void DrawScanLine(Vertex **verts, const VEC3 *pos, const VEC3 *up, const VEC3 *right, int type, float scan,
                                    float half, float width)
{
    if (DRAW_GetVertexBufferSpace__Fv() >= 6 * sizeof(Vertex)) {
        VEC3 a;
        VEC3 b;
        VEC3 c;
        VEC3 d;
        float u0;
        float u1;
        float v;

        AddScaled(&a, pos, up, CARD_HEIGHT * 0.5f);
        SubScaled(&a, &a, up, scan);
        SubScaled(&c, &a, up, CARD_HEIGHT * 0.025f);
        SubScaled(&a, &a, right, half);
        SubScaled(&c, &c, right, half);
        AddScaled(&b, &a, right, width);
        AddScaled(&d, &c, right, width);
        u1 = D_L15_00298388[type].u + CARD_WIDTH * 0.5f - half;
        u0 = u1 + width;
        v = D_L15_00298388[type].v + scan;
        PUT_QUAD(*verts, a, b, c, d, u0, v, u1, v, 0xFF0077FF, 0xFF0077FF);
    }
}

/* Draws a ray from the projector to a random point of the card. */
static __inline__ void DrawRandomRay(Vertex **verts, const VEC3 *pos, const VEC3 *up, const VEC3 *right, const VEC3 *projector,
                                     int type)
{
    float down = RandUpTo(CARD_HEIGHT);
    float across = RandRange(-CARD_WIDTH * 0.5f, CARD_WIDTH * 0.5f);
    float width = 0.01f;

    if (DRAW_GetVertexBufferSpace__Fv() >= 6 * sizeof(Vertex)) {
        VEC3 a;
        VEC3 b;
        VEC3 c;
        VEC3 d;
        float u0;
        float u1;
        float v;

        Copy(&c, projector);
        AddScaled(&a, pos, up, CARD_HEIGHT * 0.5f);
        SubScaled(&a, &a, up, down);
        AddScaled(&a, &a, right, across);
        AddScaled(&c, &c, right, width * 0.5f);
        SubScaled(&b, &a, right, width);
        SubScaled(&d, &c, right, width);
        v = D_L15_00298388[type].v + down;
        u0 = D_L15_00298388[type].u + CARD_WIDTH * 0.5f - across;
        u1 = u0 + width;
        PUT_QUAD(*verts, a, b, c, d, u0, v, u1, v, 0xFF0077FF, 0x200077FF);
    }
}

/* Draws one ray of the fan between the projector and the scan line. */
static __inline__ void DrawFanRay(Vertex **verts, const VEC3 *pos, const VEC3 *up, const VEC3 *right, const VEC3 *projector,
                                  int type, float scan, float across, float width)
{
    if (DRAW_GetVertexBufferSpace__Fv() >= 6 * sizeof(Vertex)) {
        VEC3 a;
        VEC3 b;
        VEC3 c;
        VEC3 d;
        float u0;
        float u1;
        float v;

        Copy(&c, projector);
        AddScaled(&a, pos, up, CARD_HEIGHT * 0.5f);
        SubScaled(&a, &a, up, scan);
        AddScaled(&a, &a, right, across);
        AddScaled(&c, &c, right, width * 0.5f);
        SubScaled(&b, &a, right, width);
        SubScaled(&d, &c, right, width);
        u0 = D_L15_00298388[type].u + CARD_WIDTH * 0.5f - across;
        u1 = u0 + width;
        v = D_L15_00298388[type].v + scan;
        PUT_QUAD(*verts, a, b, c, d, u0, v, u1, v, 0xFF0077FF, 0x200077FF);
    }
}

/* Draws the shaking face of the card and its back, after the queued vertices of the light. */
static __inline__ void DrawFace(Vertex **verts, const VEC3 *pos, const VEC3 *up, const VEC3 *right, int type, float shake,
                                float inset, unsigned int count)
{
    if (DRAW_GetVertexBufferSpace__Fv() >= 12 * sizeof(Vertex)) {
        VEC3 a;
        VEC3 b;
        VEC3 c;
        VEC3 d;
        float u0;
        float v0;
        float u1;
        float v1;
        unsigned int color;

        AddScaled(&a, pos, up, CARD_HEIGHT * 0.5f);
        SubScaled(&a, &a, right, CARD_WIDTH * 0.5f);
        SubScaled(&c, pos, up, CARD_HEIGHT * 0.5f);
        SubScaled(&c, &c, right, CARD_WIDTH * 0.5f);
        AddScaled(&b, &a, right, CARD_WIDTH);
        AddScaled(&d, &c, right, CARD_WIDTH);
        v0 = D_L15_00298388[type].v - shake + inset;
        u0 = D_L15_00298388[type].u + shake;
        u1 = u0 + CARD_WIDTH;
        v1 = v0 + CARD_HEIGHT + inset;
        if (u0 < D_L15_00298388[type].u + inset)
            u0 = D_L15_00298388[type].u + inset;
        if (u1 > D_L15_00298388[type].u + CARD_WIDTH)
            u1 = D_L15_00298388[type].u + CARD_WIDTH;
        if (v0 < D_L15_00298388[type].v + inset)
            v0 = D_L15_00298388[type].v + inset;
        if (v1 > D_L15_00298388[type].v + CARD_HEIGHT)
            v1 = D_L15_00298388[type].v + CARD_HEIGHT;
        color = ((int)((shake / 0.01f * 0.25f + 0.75f) * 255.0f) << 24) | 0x8080FF;
        PUT_QUAD(*verts, a, b, c, d, u1, v0, u0, v1, color, color);
        DRAW_PushMesh__FiUii(count + 6, g_HSCard_texAtlas[D_L15_00298388[type].atlas], 0);
        PUT_QUAD(*verts, a, b, c, d, u1, v0, u0, v1, 0xFF010101, 0xFF010101);
        DRAW_PushMesh__FiUii(6, g_HSCard_backMat, 0);
    }
}

void HighStakesCard_DrawOn__FP4Moby19HighStakesCardTypes(Moby *self, int type)
{
    HighStakesCardState *state = self->state;
    VEC3 pos;
    VEC3 up;
    VEC3 right;
    Vertex *verts;
    Vertex *start;
    float shake;
    float scan;
    unsigned int i;

    start = DRAW_GetVertexBuffer__Fv();
    verts = start;
    shake = RandRange(-0.01f, 0.01f);
    Copy(&pos, (const VEC3 *)&self->pos);
    Copy(&up, (const VEC3 *)&self->up);
    Copy(&right, (const VEC3 *)&self->right);

    state->scan += state->scanSpeed;
    if (state->scan > CARD_HEIGHT) {
        state->scan = 0.0f;
        if (RandInt(100) < 5)
            state->fanActive = 1;
        else
            state->fanActive = 0;
    }
    scan = state->scan;
    DrawScanLine(&verts, &pos, &up, &right, type, scan, CARD_WIDTH * 0.5f, CARD_WIDTH);

    for (i = 0; i < RANDOM_RAYS; i++)
        DrawRandomRay(&verts, &pos, &up, &right, &state->projector, type);
    if (state->fanActive) {
        for (i = 0; i < FAN_RAYS; i++) {
            if ((rand() & 3) == 0)
                DrawFanRay(&verts, &pos, &up, &right, &state->projector, type, scan,
                           CARD_WIDTH * 0.5f - (float)i * (CARD_WIDTH / FAN_RAYS), CARD_WIDTH / FAN_RAYS);
        }
    }

    DrawFace(&verts, &pos, &up, &right, type, shake, 0.0f, ((unsigned int)verts - (unsigned int)start) / sizeof(Vertex));
}
