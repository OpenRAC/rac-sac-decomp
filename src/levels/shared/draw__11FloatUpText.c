/* draw__11FloatUpText -- 1304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a text that floats up from a moby: finds its place on the screen,
 * grows it with its depth and fades it out as its time runs down. The
 * function after it draws all the texts that are in use.
 *
 * The limits and scales of the screen are read from the render context like the
 * other projection values, but their values are never used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct DRAW_RenderContext {
    float m[4][4];                      /* 0x00 */
    char pad_40[0x80];
    float centerX;                      /* 0xC0 */
    float centerY;                      /* 0xC4 */
    float centerZ;                      /* 0xC8 */
    float limitX;                       /* 0xCC */
    float limitY;                       /* 0xD0 */
    float scaleX;                       /* 0xD4 */
    float scaleY;                       /* 0xD8 */
} DRAW_RenderContext;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
} Moby;

typedef struct FloatUpTextConfig {
    unsigned int duration;              /* 0x00 */
    int textId;                         /* 0x04 */
    float height;                       /* 0x08 */
    unsigned int color;                 /* 0x0C */
} FloatUpTextConfig;

typedef struct FloatUpText {
    char pad_00[0xC];
    const FloatUpTextConfig *config;    /* 0x0C */
    int textId;                         /* 0x10 */
    unsigned int timer;                 /* 0x14 */
    Moby *moby;                         /* 0x18 */
    struct FloatUpText *next;           /* 0x1C */
} FloatUpText;

typedef struct FloatUpTextList {
    FloatUpText *used;                  /* 0x00 */
    FloatUpText *free;                  /* 0x04 */
} FloatUpTextList;

typedef struct ActorBlock {
    struct ActorBlock *next;            /* 0x00 */
    char pad_04[8];
    FloatUpTextList *list;              /* 0x0C */
} ActorBlock;

extern ActorBlock *D_L01_003B2C50;

extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);

static __inline__ void Add(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ const float *Clamp(const float *v, const float *low, const float *high)
{
    return *v < *low ? low : *high < *v ? high : v;
}

/* Projects a point to the screen; leaves the function when it is behind the camera. */
#define PROJECT(p, screenX, screenY, depth)                                         \
    do {                                                                            \
        x = (p).x * m00 + (p).y * m10 + (p).z * m20 + m30;                          \
        y = (p).x * m01 + (p).y * m11 + (p).z * m21 + m31;                          \
        z = (p).x * m02 + (p).y * m12 + (p).z * m22 + m32;                          \
        w = (p).x * m03 + (p).y * m13 + (p).z * m23 + m33;                          \
        if (w < 0.01f)                                                              \
            return;                                                                 \
        inv = 1.0f / w;                                                             \
        screenX = (int)(centerX + x * inv);                                         \
        screenY = (int)(centerY + y * inv);                                         \
        depth = (int)(centerZ + z * inv);                                           \
    } while (0)

void draw__11FloatUpText(FloatUpText *self)
{
    float age;
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    float x, y, z, w, inv, scale;
    int depth;
    short textX, textY;

    if (self->moby == 0)
        return;
    age = (float)(self->config->duration - self->timer);
    {
    VEC3 pos = {0.0f, age * self->config->height + 0.5f};

    age = age / (float)self->config->duration;
    Add(&pos, &self->moby->pos);

    centerX = DRAW_GetRenderContext__Fb(0)->centerX;
    centerY = DRAW_GetRenderContext__Fb(0)->centerY;
    centerZ = DRAW_GetRenderContext__Fb(0)->centerZ;
    limitX = DRAW_GetRenderContext__Fb(0)->limitX;
    limitY = DRAW_GetRenderContext__Fb(0)->limitY;
    scaleX = DRAW_GetRenderContext__Fb(0)->scaleX;
    scaleY = DRAW_GetRenderContext__Fb(0)->scaleY;
    m00 = DRAW_GetRenderContext__Fb(0)->m[0][0];
    m01 = DRAW_GetRenderContext__Fb(0)->m[0][1];
    m02 = DRAW_GetRenderContext__Fb(0)->m[0][2];
    m03 = DRAW_GetRenderContext__Fb(0)->m[0][3];
    m10 = DRAW_GetRenderContext__Fb(0)->m[1][0];
    m11 = DRAW_GetRenderContext__Fb(0)->m[1][1];
    m12 = DRAW_GetRenderContext__Fb(0)->m[1][2];
    m13 = DRAW_GetRenderContext__Fb(0)->m[1][3];
    m20 = DRAW_GetRenderContext__Fb(0)->m[2][0];
    m21 = DRAW_GetRenderContext__Fb(0)->m[2][1];
    m22 = DRAW_GetRenderContext__Fb(0)->m[2][2];
    m23 = DRAW_GetRenderContext__Fb(0)->m[2][3];
    m30 = DRAW_GetRenderContext__Fb(0)->m[3][0];
    m31 = DRAW_GetRenderContext__Fb(0)->m[3][1];
    m32 = DRAW_GetRenderContext__Fb(0)->m[3][2];
    m33 = DRAW_GetRenderContext__Fb(0)->m[3][3];

    PROJECT(pos, textX, textY, depth);
    textX += 240;
    textY += 136;
    HUD_FontSetColor__FUi((self->config->color & 0xFFFFFF) | ((int)((1.0f - age) * 255.0f) << 24));
    scale = (float)depth * (12.0f / 65535.0f) * 0.15f;
    {
        float low = 1.0f;
        float high = 3.0f;

        scale = *Clamp(&scale, &low, &high);
    }
    HUD_FontPrintCenterScaled__FssPCcff(textX, textY, GetStr__Fi(self->config->textId), scale, scale);
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    }
}

void func_L01_123E30(void *data)
{
    ActorBlock *block;

    for (block = D_L01_003B2C50; block != 0; block = block->next) {
        FloatUpText *text = block->list->used;

        while (text != 0) {
            FloatUpText *current = text;

            text = text->next;
            draw__11FloatUpText(current);
        }
    }
}
