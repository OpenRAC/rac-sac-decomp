/* GadgetBot_DrawHUD__FPC18DRAW_RenderContextPv -- 2180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the status panel of one gadget bot at the bottom of the screen: its portrait, its colored frame, its
 * health bar and, for a bot other than the controlled one, an arrow around the portrait that points toward the
 * bot and fades in with the distance. When the view direction has no horizontal length its flat version is
 * read without having been set, as the game does. Before it draws the arrow it asks again whether the bot is
 * the controlled one, although only another bot has an arrow; the retail code does this too.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct GadgetBotData {
    char pad_000[0x218];
    int slot;                               /* 0x218 */
} GadgetBotData;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    GadgetBotData *data;                    /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;                     /* 0x6C */
} Moby;

typedef struct DRAW_RenderContext {
    char pad_00[0x60];
    VEC4 forward;                           /* 0x60 */
} DRAW_RenderContext;

typedef struct SpriteVert {
    short u, v;                             /* 0x00 */
    short x, y, z;                          /* 0x04 */
} SpriteVert;

typedef struct ColorVert {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
} ColorVert;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern int GadgetBot_IsDead__FP4Moby(Moby *moby);
extern float GadgetBot_GetHpPercent__FP4Moby(Moby *moby);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(const VEC4 *forward, const VEC2 *point);
extern float sqrtf(float x);
extern float acosf(float x);
extern float cosf(float x);
extern float floorf(float x);
extern int g_ParticleTextureHandles[];
extern Moby *D_L04_00289A14;

/* Moves a panel edge when the bot is the controlled one. */
static __inline__ void MoveForPlayer(const Moby *moby, int *edge, int amount)
{
    if (GadgetBot_GetPlayer__Fv() == moby) {
        *edge += amount;
    }
}

/* Gives the height of the panel's upper edge, which is higher for the controlled bot. */
static __inline__ void GetPanelTop(const Moby *moby, int *top)
{
    if (GadgetBot_GetPlayer__Fv() == moby) {
        *top = 190;
    } else {
        *top = 200;
    }
}

static __inline__ void SubtractFlat(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

/* Normalizes a 2D vector and returns its length; a very short vector is left alone and gives 0. The local
 * scale holds the squared length first. */
static __inline__ float Normalize(VEC2 *out, const VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-7f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    return length;
}

/* Normalizes the horizontal part of a vector and returns its length; "out" is not set when that part is very
 * short, and the result is 0. The local scale holds the squared length first. */
static __inline__ float NormalizeFlat(VEC2 *out, const float *v)
{
    float one = 1.0f;
    float scale = v[0] * v[0] + v[2] * v[2];
    float length;

    if (scale < 9.5367431640625e-7f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v[0];
    out->y = scale * v[2];
    return length;
}

static __inline__ float Dot(const VEC2 *a, const VEC2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float wrapped = angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
    float c = cosf(wrapped);
    float s = Sqrt(1.0f - c * c);

    if (wrapped < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

void GadgetBot_DrawHUD__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, Moby *moby)
{
/* Writes one corner of a sprite. */
#define PUT_SPRITE_CORNER(vertex, s, t, px, py, pz) \
    do { \
        SpriteVert *corner_ = (vertex); \
\
        corner_->u = (s); \
        corner_->v = (t); \
        corner_->x = (px); \
        corner_->y = (py); \
        corner_->z = (pz); \
    } while (0)

/* Writes the two corners of a panel sprite. */
#define PUT_PANEL_SPRITE(vertices, bot, x0, x1, y1, pz) \
    do { \
        SpriteVert *first_ = &(vertices)[0]; \
        int top_; \
\
        GetPanelTop((bot), &top_); \
        first_->u = 0; \
        first_->v = 0; \
        first_->x = (x0); \
        first_->y = top_; \
        first_->z = (pz); \
        PUT_SPRITE_CORNER(&(vertices)[1], 64, 64, x1, y1, pz); \
    } while (0)

/* Writes one coloured corner. */
#define PUT_VERTEX(vertex, st, rgba, px, py, pz) \
    do { \
        ColorVert *vertex_ = (vertex); \
\
        vertex_->uv = (st); \
        vertex_->color = (rgba); \
        vertex_->x = (px); \
        vertex_->y = (py); \
        vertex_->z = (pz); \
    } while (0)

/* Writes the two corners of a coloured panel sprite. */
#define PUT_PANEL_FRAME(vertices, bot, rgba, x0, x1, y1, pz) \
    do { \
        ColorVert *first_ = &(vertices)[0]; \
        int top_; \
\
        GetPanelTop((bot), &top_); \
        first_->y = top_; \
        first_->uv = 0; \
        first_->x = (x0); \
        first_->z = (pz); \
        first_->color = (rgba); \
        PUT_VERTEX(&(vertices)[1], 0x400040, rgba, x1, y1, pz); \
    } while (0)

/* Writes a four-cornered strip; its first and last corners are doubled. */
#define PUT_QUAD(vertices, colorA, xA, yA, colorB, xB, yB, colorC, xC, yC, colorD, xD, yD, pz) \
    do { \
        PUT_VERTEX(&(vertices)[0], 0x400000, colorA, xA, yA, pz); \
        PUT_VERTEX(&(vertices)[1], 0x400000, colorA, xA, yA, pz); \
        PUT_VERTEX(&(vertices)[2], 0, colorB, xB, yB, pz); \
        PUT_VERTEX(&(vertices)[3], 0x400040, colorC, xC, yC, pz); \
        PUT_VERTEX(&(vertices)[4], 0x40, colorD, xD, yD, pz); \
        PUT_VERTEX(&(vertices)[5], 0x40, colorD, xD, yD, pz); \
    } while (0)

/* Splits a colour into its opacity, from 0 to 255, and the rest. */
#define SPLIT_COLOR(argb, opacity, rgb) \
    do { \
        (opacity) = (float)((argb) >> 24); \
        (rgb) = (argb) & 0xFFFFFF; \
    } while (0)

/* The place of an arrow corner, turned round the middle of the portrait. */
#define TURNED_X(dx, dy) ((int)(centerX + ((dx) * c - (dy) * s)))
#define TURNED_Y(dx, dy) ((int)(centerY + ((dy) * c + (dx) * s)))

    GadgetBotData *data = moby->data;
    ColorVert *arrow = 0;
    ColorVert *bar;
    SpriteVert *portrait;
    ColorVert *frame;
    unsigned int material;
    int left;
    int right;
    int texture;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, g_ParticleTextureHandles[228], 0, 0, 1, 1, 0, 1, 10, 0);
    if (moby != GadgetBot_GetPlayer__Fv()) {
        arrow = (ColorVert *)_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(6, material, 0);
    }
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, g_ParticleTextureHandles[318], 0, 0, 1, 1, 0, 0, 10, 0);
    bar = (ColorVert *)_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(6, material, 0);
    left = -((data->slot + 1) * 40) - (data->slot + 1) * 20 + 420;
    right = left + 40;
    MoveForPlayer(moby, &right, 10);
    if (GadgetBot_IsDead__FP4Moby(moby)) {
        texture = g_ParticleTextureHandles[127];
    } else if (moby == D_L04_00289A14) {
        texture = g_ParticleTextureHandles[128];
    } else {
        texture = g_ParticleTextureHandles[129];
    }
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, texture, 1, 1, 0, 1, 0, 0, 9, 2);
    portrait = (SpriteVert *)_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(2, material, 0);
    if (portrait != 0) {
        PUT_PANEL_SPRITE(portrait, moby, left, right, 240, -16);
    }
    if (!GadgetBot_IsDead__FP4Moby(moby)) {
        material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, g_ParticleTextureHandles[130], 0, 0, 1, 1, 0, 3, 10, 2);
        frame = (ColorVert *)_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(2, material, 0);
        if (frame != 0) {
            PUT_PANEL_FRAME(frame, moby, moby->color, left, right, 240, -8);
        }
    }
    if (bar != 0) {
        float health = GadgetBot_GetHpPercent__FP4Moby(moby);
        unsigned int startColor;
        unsigned int endColor;
        int barRight;

        barRight = (int)((right - left) * health) + left;
        if (GadgetBot_IsDead__FP4Moby(moby)) {
            endColor = MU_LerpColor__FUiUif(0xFF000000, 0xFFFF0000, health);
            startColor = endColor;
        } else {
            startColor = 0xFF0000FF;
            endColor = MU_LerpColor__FUiUif(0xFF0000FF, 0xFF00FF00, health);
        }
        PUT_QUAD(bar, startColor, left, 255, startColor, left, 250, endColor, barRight, 255, endColor, barRight, 250, -7);
    }
    if (arrow != 0 && moby != GadgetBot_GetPlayer__Fv()) {
        VEC2 toBot;
        VEC2 view;
        float dot;
        float distance;
        float length;
        float fade;
        float angle;
        float s;
        float c;
        float lowest;
        float highest;
        float nearest;
        float farthest;
        float opacity;
        unsigned int alpha;
        unsigned int color;
        int centerX;
        int centerY;
        int arrowLeft;
        int arrowTop;
        int arrowRight;
        int arrowBottom;

        SubtractFlat(&toBot, &moby->pos, &GadgetBot_GetPlayer__Fv()->pos);
        length = Normalize(&toBot, &toBot);
        distance = length;
        NormalizeFlat(&view, &context->forward.x);
        centerX = left + 20;
        centerY = 220;
        dot = Dot(&view, &toBot);
        lowest = -1.0f;
        highest = 1.0f;
        dot = *Clamp(&dot, &lowest, &highest);
        angle = acosf(dot);
        if (GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(&context->forward, &toBot)) {
            angle = -angle;
        }
        SinCos(angle, &s, &c);
        arrowTop = -33;
        arrowBottom = -17;
        arrowLeft = -8;
        arrowRight = 8;
        nearest = 3.0f;
        farthest = 4.0f;
        fade = *Clamp(&distance, &nearest, &farthest) - 3.0f;
        SPLIT_COLOR(0xFFFF3333, opacity, color);
        opacity *= fade;
        alpha = (int)opacity << 24;
        color |= alpha;
        PUT_QUAD(arrow, color, TURNED_X(arrowLeft, arrowBottom), TURNED_Y(arrowLeft, arrowBottom),
                 color, TURNED_X(arrowLeft, arrowTop), TURNED_Y(arrowLeft, arrowTop),
                 alpha, TURNED_X(arrowRight, arrowBottom), TURNED_Y(arrowRight, arrowBottom),
                 color, TURNED_X(arrowRight, arrowTop), TURNED_Y(arrowRight, arrowTop), -1);
    }
}
