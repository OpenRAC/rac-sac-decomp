/* HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb -- 3796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a card that is only partly there. Between two cards it moves on the way
 * from one to the other and sheds dust at both ends; otherwise rays from the
 * projector build it, a fan of them running to the edge of the visible part. Then
 * come the slightly shaking face, cut at that edge, and its dark back. The game
 * sets the dust's position twice, gives a lower edge that is already zero the zero
 * upper edge again, adds an inset of zero to the texture edges of the face, and
 * its loop over the random rays runs only once. The scan height is set to zero
 * first and then overwritten.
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

typedef struct DustConfig {
    float size[4];                          /* 0x00 */
    char pad_10[8];
    float speed[2];                         /* 0x18 */
    char pad_20[0x18];
} DustConfig;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                               /* 0x00 */
    float field_0C;                         /* 0x0C */
    float field_10;                         /* 0x10 */
    float field_14;                         /* 0x14 */
    float field_18;                         /* 0x18 */
    const DustConfig *config;               /* 0x1C */
} DUST_SphereEmitter;

typedef struct HighStakesCardState {
    float scan;                             /* 0x00 */
    unsigned char fanActive;                /* 0x04 */
    char pad_05[7];
    VEC3 projector;                         /* 0x0C */
    struct Moby *other;                     /* 0x18 */
    float emitCount;                        /* 0x1C */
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
#define TEXTURE_INSET 0.0f
#define RANDOM_RAYS 1
#define FAN_RAYS 60
#define RAND_UNIT() ((float)rand() * (1.0f / 2147483648.0f))

extern const CardFace D_L15_00298388[];
extern unsigned int g_HSCard_texAtlas[];
extern unsigned int g_HSCard_backMat;
extern const DustConfig D_L15_00298460;
extern int D_L15_00259808;
extern float sqrtf(float x);
extern float floorf(float x);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int kind, const DUST_SphereEmitter *emitter, int count, float start, float step);

extern int rand(void);
extern Vertex *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern void DRAW_PushMesh__FiUii(int numVerts, unsigned int material, int numIndices);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + RAND_UNIT() * range;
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

/* out = a * (1 - t) + b * t */
static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void ScaleDust(DustConfig *config, float scale)
{
    config->size[3] *= scale;
    config->size[2] *= scale;
    config->size[1] *= scale;
    config->size[0] *= scale;
    config->speed[1] *= scale;
    config->speed[0] *= scale;
}

/* Emits the whole particles that are due and keeps the fraction for the next frame. */
static __inline__ void EmitDust(int kind, const DUST_SphereEmitter *emitter, float *carry, float amount)
{
    float step = amount != 0.0f ? 1.0f / amount : 0.0f;
    float before = *carry;
    float total = before + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(kind, emitter, (int)whole, (1.0f - before) * step, step);
        *carry = total - whole;
    } else {
        *carry = total;
    }
}

/* Draws a ray from the projector to a random point of the card. */
static __inline__ void DrawRandomRay(const VEC3 *pos, const VEC3 *up, const VEC3 *right, const VEC3 *projector,
                                     int type, Vertex **verts)
{
    float down = RandRange(0.0f, CARD_HEIGHT);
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
        u0 = D_L15_00298388[type].u + CARD_WIDTH * 0.5f - across;
        v = D_L15_00298388[type].v + down;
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
                                float top, float bottom, unsigned int count)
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

        AddScaled(&a, pos, up, CARD_HEIGHT * 0.5f - top);
        SubScaled(&a, &a, right, CARD_WIDTH * 0.5f);
        SubScaled(&c, pos, up, bottom + CARD_HEIGHT * 0.5f);
        SubScaled(&c, &c, right, CARD_WIDTH * 0.5f);
        AddScaled(&b, &a, right, CARD_WIDTH);
        AddScaled(&d, &c, right, CARD_WIDTH);
        v0 = D_L15_00298388[type].v - shake + top;
        u0 = D_L15_00298388[type].u + shake;
        u1 = u0 + CARD_WIDTH;
        v1 = v0 + CARD_HEIGHT + bottom;
        if (u0 < D_L15_00298388[type].u + TEXTURE_INSET)
            u0 = D_L15_00298388[type].u + TEXTURE_INSET;
        if (u1 > D_L15_00298388[type].u + CARD_WIDTH)
            u1 = D_L15_00298388[type].u + CARD_WIDTH;
        if (v0 < D_L15_00298388[type].v + TEXTURE_INSET)
            v0 = D_L15_00298388[type].v + TEXTURE_INSET;
        if (v1 > D_L15_00298388[type].v + CARD_HEIGHT)
            v1 = D_L15_00298388[type].v + CARD_HEIGHT;
        color = ((int)((shake / 0.01f * 0.25f + 0.75f) * 255.0f) << 24) | 0x8080FF;
        PUT_QUAD(*verts, a, b, c, d, u1, v0, u0, v1, color, color);
        DRAW_PushMesh__FiUii(count + 6, g_HSCard_texAtlas[D_L15_00298388[type].atlas], 0);
        PUT_QUAD(*verts, a, b, c, d, u1, v0, u0, v1, 0xFF010101, 0xFF010101);
        DRAW_PushMesh__FiUii(6, g_HSCard_backMat, 0);
    }
}

void HighStakesCard_DrawPartial__FP4Moby19HighStakesCardTypesfb(Moby *self, int type, float amount, int fan)
{
    HighStakesCardState *state = self->state;
    VEC3 pos;
    VEC3 up;
    VEC3 right;
    Vertex *verts;
    Vertex *start;
    float shake;
    float top;
    float bottom;
    unsigned int i;

    start = DRAW_GetVertexBuffer__Fv();
    verts = start;
    shake = RandRange(-0.01f, 0.01f);
    state->scan = 0.0f;
    state->fanActive = 0;
    bottom = state->scan;
    top = bottom;
    if (amount <= 1.0f) {
        bottom = (1.0f - amount) * -CARD_HEIGHT;
        state->scan = bottom + CARD_HEIGHT;
    }
    if (amount > 1.0f) {
        bottom = top;
        top = (amount - 1.0f) * CARD_HEIGHT;
        state->scan = top;
    }
    Copy(&pos, (const VEC3 *)&self->pos);
    Copy(&up, (const VEC3 *)&self->up);
    Copy(&right, (const VEC3 *)&self->right);

    if (state->other != 0) {
        {
            float size;

            {
                DUST_SphereEmitter emitter;
                DustConfig config;

                Copy(&emitter.pos, (const VEC3 *)&self->pos);
                emitter.field_0C = 0.0f;
                emitter.field_10 = 0.05f;
                emitter.field_14 = -1.0f;
                emitter.field_18 = 1.0f;
                size = Length((const VEC3 *)&self->forward);
                config = D_L15_00298460;
                ScaleDust(&config, size);
                emitter.config = &config;
                Copy(&emitter.pos, (const VEC3 *)&self->pos);
                EmitDust(D_L15_00259808, &emitter, &state->emitCount, 1.0f);
                Copy(&emitter.pos, (const VEC3 *)&state->other->pos);
                EmitDust(D_L15_00259808, &emitter, &state->emitCount, 1.0f);
            }
        }
        if (amount > 1.0f)
            Lerp(&pos, (const VEC3 *)&self->pos, (const VEC3 *)&state->other->pos, amount - 1.0f);
        else
            Lerp(&pos, (const VEC3 *)&self->pos, (const VEC3 *)&state->other->pos, 1.0f - amount);
    } else {
        for (i = 0; i < RANDOM_RAYS; i++)
            DrawRandomRay(&pos, &up, &right, &state->projector, type, &verts);
        if (fan) {
            for (i = 0; i < FAN_RAYS; i++) {
                if ((rand() & 3) == 0)
                    DrawFanRay(&verts, &pos, &up, &right, &state->projector, type, state->scan,
                               CARD_WIDTH * 0.5f - (float)i * (CARD_WIDTH / FAN_RAYS), CARD_WIDTH / FAN_RAYS);
            }
        }
    }

    DrawFace(&verts, &pos, &up, &right, type, shake, top, bottom,
             ((unsigned int)verts - (unsigned int)start) / sizeof(Vertex));
}
