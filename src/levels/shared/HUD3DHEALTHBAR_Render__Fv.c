/* HUD3DHEALTHBAR_Render__Fv -- 1140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the health bars that float over objects of the world: each active and
 * visible bar is projected to the screen and drawn as a framed bar whose
 * colour goes from red to green with the remaining health.
 * The original fetches the render context once for every value, also for the
 * values that are never used afterwards.
 */

typedef unsigned int u32;

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct HUD_BoundingBox16 {
    int left;           /* 0x00 */
    int top;            /* 0x04 */
    int right;          /* 0x08 */
    int bottom;         /* 0x0C */
} HUD_BoundingBox16;

typedef struct DRAW_RenderContext {
    float m[4][4];              /* 0x00 */
    char pad_40[0x80];
    float centerX;              /* 0xC0 */
    float centerY;              /* 0xC4 */
    float centerZ;              /* 0xC8 */
    float limitX;               /* 0xCC */
    float limitY;               /* 0xD0 */
    float scaleX;               /* 0xD4 */
    float scaleY;               /* 0xD8 */
} DRAW_RenderContext;

typedef struct HealthBar {
    VEC3 pos;           /* 0x00 */
    float alpha;        /* 0x0C */
    int unk_10;         /* 0x10 */
    int active;         /* 0x14 */
    float health;       /* 0x18 */
    float maxHealth;    /* 0x1C */
    char pad_20[8];
} HealthBar;

extern HealthBar D_L01_003AA710[8];

extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern void HUD_DrawWidget3d__FUiUciifffUif(u32 widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, u32 color, float time);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(u32 widget, HUD_BoundingBox16 *box, float time);
extern void SetCenterX__17HUD_BoundingBox16i(HUD_BoundingBox16 *box, int x);
extern void SetCenterY__17HUD_BoundingBox16i(HUD_BoundingBox16 *box, int y);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, u32 color);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short x, short y, short r, short b, float sx, float sy,
    u32 c0, u32 c1, u32 c2, u32 c3, float zero);
extern u32 COLOR_Lerp__FUiUif(u32 from, u32 to, float t);

static __inline__ int IsSet(const int *flag)
{
    return *flag;
}

static __inline__ int IsVisible(u32 i)
{
    return IsSet(&D_L01_003AA710[i].active) && D_L01_003AA710[i].alpha != 0.0f;
}

static __inline__ int GetAlpha(const HealthBar *bar)
{
    return (int)(bar->alpha * 255.0f);
}

static __inline__ float GetRatio(u32 i)
{
    return D_L01_003AA710[i].health / D_L01_003AA710[i].maxHealth;
}

/* Draws a widget at a point of the screen, at its own size. */
static __inline__ void DrawWidgetAt(u32 widget, int x, int y, u32 color)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 1, x, y, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

/* Projects a point of the world to the screen, or gives up when it is too close. */
#define PROJECT(screenX, screenY, point, tooClose) \
    do { \
        const VEC3 *world = &(point); \
        float px = world->x * m00 + world->y * m10 + world->z * m20 + m30; \
        float py = world->x * m01 + world->y * m11 + world->z * m21 + m31; \
        float w = world->x * m03 + world->y * m13 + world->z * m23 + m33; \
        float inv; \
        if (w < 1.0f) \
            goto tooClose; \
        inv = 1.0f / w; \
        screenX = (int)(centerX + px * inv); \
        screenY = (int)(centerY + py * inv); \
    } while (0)

void HUD3DHEALTHBAR_Render__Fv(void)
{
    float centerX, centerY, centerZ;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13;
    float m20, m21, m22, m23, m30, m31, m32, m33;
    u32 i;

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

    for (i = 0; i < 8; i++) {
        unsigned char visible = IsVisible(i);

        if (visible) {
            float ratio = GetRatio(i);
            unsigned char alpha = GetAlpha(&D_L01_003AA710[i]);
            HUD_BoundingBox16 box;
            u32 fade;
            int x, y, filled;

            PROJECT(x, y, D_L01_003AA710[i].pos, next);
            x += 240;
            y += 136;
            fade = alpha << 24;
            DrawWidgetAt(0x370, x, y, fade | 0xFFFFFF);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x46, &box, 0.0f);
            SetCenterX__17HUD_BoundingBox16i(&box, x);
            SetCenterY__17HUD_BoundingBox16i(&box, y);
            HUD_DrawRectangleSimpleArea__FssssUi(box.left - 1, box.top - 1, box.right + 1, box.bottom + 1, fade | 0x202020);
            HUD_DrawRectangleSimpleArea__FssssUi(box.left, box.top, box.right, box.bottom, fade);
            filled = (int)((float)GetWidth__17HUD_BoundingBox16(&box) * ratio);
            if (ratio > 0.0f) {
                u32 low = fade | 0xFF;
                u32 high = (COLOR_Lerp__FUiUif(0xFF0000FF, 0xFF00FF00, ratio) & 0xFFFFFF) | fade;

                HUD_DrawRectangleArea__FssssffUiUiUiUif(box.left + 1, box.top, box.left + filled, box.bottom + 1,
                                                        1.0f, 1.0f, low, high, low, high, 0.0f);
            }
        }
next:;
    }
}
