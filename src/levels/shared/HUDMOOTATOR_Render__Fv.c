/* HUDMOOTATOR_Render__Fv -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the mootator notice: the icon, the box split at the current fill level,
 * the optional marker on the split and the caption.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct HUDMOOTATOR_Data {
    int framesLeft;                 /* 0x00 */
    unsigned int opacity;           /* 0x04 */
    float fill;                     /* 0x08 */
    unsigned int emptyColor;        /* 0x0C */
    unsigned int fillColor;         /* 0x10 */
    unsigned char showMarker;       /* 0x14 */
    int captionId;                  /* 0x18 */
} HUDMOOTATOR_Data;

extern HUDMOOTATOR_Data HUDMOOTATOR_g_Data;

extern int HUDMOOTATOR_IsShowing__Fv(void);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX,
                                            float scaleY, float angle, unsigned int color, float time);
struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *b < *a ? b : a;
}

static __inline__ unsigned int LimitAlpha(unsigned int color, const unsigned int *opacity)
{
    unsigned int alpha = color >> 24;

    return (color & 0xFFFFFF) | (*Min(&alpha, opacity) << 24);
}

static __inline__ void DrawWidget(unsigned int widget, unsigned char mode, int x, int y)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, mode, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void HUDMOOTATOR_Render__Fv(void)
{
    HUD_BoundingBox16 empty;
    HUD_BoundingBox16 fill;

    if (HUDMOOTATOR_g_Data.opacity != 0 && HUDMOOTATOR_IsShowing__Fv()) {
        unsigned int emptyColor;
        unsigned int fillColor;
        int split;

        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x28, &empty, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x28, &fill, 0.0f);
        split = empty.bottom - GetHeight__17HUD_BoundingBox16(&empty) * HUDMOOTATOR_g_Data.fill;
        empty.bottom = split;
        fill.top = split;
        emptyColor = LimitAlpha(HUDMOOTATOR_g_Data.emptyColor, &HUDMOOTATOR_g_Data.opacity);
        fillColor = LimitAlpha(HUDMOOTATOR_g_Data.fillColor, &HUDMOOTATOR_g_Data.opacity);
        DrawWidget(0x35C, 0, 0, 0);
        HUD_DrawRectangleSimpleArea__FssssUi(empty.left, empty.top, empty.right, empty.bottom, emptyColor);
        HUD_DrawRectangleSimpleArea__FssssUi(fill.left, fill.top, fill.right, fill.bottom, fillColor);
        if (HUDMOOTATOR_g_Data.showMarker) {
            DrawWidget(0x35D, 1, GetCenterX__17HUD_BoundingBox16(&empty), split);
        }
        if (HUDMOOTATOR_g_Data.captionId != 0) {
            HUD_BoundingBox16 caption;
            short x;
            short y;

            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x29, &caption, 0.0f);
            x = caption.right - 2;
            y = GetCenterY__17HUD_BoundingBox16(&caption);
            HUD_FontPrintRight__FssPCc(x, y, GetStr__Fi(HUDMOOTATOR_g_Data.captionId));
        }
    }
}
