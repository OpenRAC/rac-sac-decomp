/* HUDGENHEALTHBAR_Render__FUi -- 676 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a health bar: its frame, background, coloured fill and optional marker.
 */

typedef struct HUD_BoundingBox16 { int left, top, right, bottom; } HUD_BoundingBox16;
typedef struct HealthBar {
    int timer;                      /* 0x00: frames left before fading out */
    int alpha;                      /* 0x04 */
    unsigned int color0;            /* 0x08 */
    unsigned int color1;            /* 0x0C */
    unsigned char marker;           /* 0x10 */
    float fraction;                 /* 0x14 */
    int x;                          /* 0x18 */
    int y;                          /* 0x1C */
} HealthBar;

extern HealthBar HUDGENHEALTHBAR_g_Data[];

extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void SetCenterX__17HUD_BoundingBox16i(HUD_BoundingBox16 *box, int x);
extern void SetCenterY__17HUD_BoundingBox16i(HUD_BoundingBox16 *box, int y);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void *HUD_DrawRectangleSimpleArea__FssssUi(short left, short top, short right, short bottom, unsigned int color);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short left, short top, short right, short bottom, float scaleX, float scaleY, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float time);

#define WITH_ALPHA(color, alpha) (((color) & 0xFFFFFF) | ((unsigned char)(alpha) << 24))

/* Draws a widget at its own size. */
static __inline__ void DrawWidget(unsigned int widget, int x, int y, unsigned int color)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 1, x, y, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void HUDGENHEALTHBAR_Render__FUi(unsigned int index)
{
    HUD_BoundingBox16 box, marker;
    int width;

    if (HUDGENHEALTHBAR_g_Data[index].alpha == 0)
        return;
    DrawWidget(0x35F, HUDGENHEALTHBAR_g_Data[index].x, HUDGENHEALTHBAR_g_Data[index].y,
               WITH_ALPHA(0xFFFFFF, HUDGENHEALTHBAR_g_Data[index].alpha));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x2B, &box, 0.0f);
    SetCenterX__17HUD_BoundingBox16i(&box, HUDGENHEALTHBAR_g_Data[index].x);
    SetCenterY__17HUD_BoundingBox16i(&box, HUDGENHEALTHBAR_g_Data[index].y);
    HUD_DrawRectangleSimpleArea__FssssUi(box.left - 1, box.top - 1, box.right + 1, box.bottom + 1,
                                         WITH_ALPHA(0x202020, HUDGENHEALTHBAR_g_Data[index].alpha));
    HUD_DrawRectangleSimpleArea__FssssUi(box.left, box.top, box.right, box.bottom,
                                         WITH_ALPHA(0, HUDGENHEALTHBAR_g_Data[index].alpha));
    width = GetWidth__17HUD_BoundingBox16(&box) * HUDGENHEALTHBAR_g_Data[index].fraction;
    if (HUDGENHEALTHBAR_g_Data[index].fraction > 0.0f) {
        unsigned int color0 = WITH_ALPHA(HUDGENHEALTHBAR_g_Data[index].color0, HUDGENHEALTHBAR_g_Data[index].alpha);
        unsigned int color1 = WITH_ALPHA(HUDGENHEALTHBAR_g_Data[index].color1, HUDGENHEALTHBAR_g_Data[index].alpha);

        HUD_DrawRectangleArea__FssssffUiUiUiUif(box.left + 1, box.top, box.left + width, box.bottom + 1,
                                                1.0f, 1.0f, color0, color1, color0, color1, 0.0f);
    }
    if (HUDGENHEALTHBAR_g_Data[index].marker) {
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x2A, &marker, 0.0f);
        SetCenterX__17HUD_BoundingBox16i(&marker, box.left + width);
        SetCenterY__17HUD_BoundingBox16i(&marker, HUDGENHEALTHBAR_g_Data[index].y);
        DrawWidget(0x35E, GetCenterX__17HUD_BoundingBox16(&marker), GetCenterY__17HUD_BoundingBox16(&marker),
                   WITH_ALPHA(0xFFFFFF, HUDGENHEALTHBAR_g_Data[index].alpha));
    }
}
