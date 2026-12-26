/* HUDHELP_Render__Fv -- 960 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the help window: the text area scaled by the opening animation, and the
 * two end caps beside it.
 */

typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    HUD_BoundingBox16 rect; /* 0x00 */
    int unk_10;
    const char *text;       /* 0x14 */
    char pad_18[8];
    unsigned int flags;     /* 0x20 */
    char unk_24;
    unsigned char lineCount; /* 0x25 */
    char pad_26[0x32];
} tFontPrintWindowData;

typedef struct HelpAnim {
    int time;       /* 0x00 */
    float scaleX;   /* 0x04 */
    float scaleY;   /* 0x08 */
    signed char id; /* 0x0C */
} HelpAnim;

extern tFontPrintWindowData D_L01_003A2EA8;
extern HUD_BoundingBox16 D_L01_003A2F00; /* end cap area */
extern HUD_BoundingBox16 D_L01_003A2F20; /* text area */
extern HelpAnim D_L01_003A2F30;
extern int D_L01_0025CB7C;          /* opacity */
extern unsigned int D_L01_0025CB80; /* text color */
extern unsigned int D_L01_0025CB8C; /* left cap widget */
extern unsigned int D_L01_0025CB90; /* right cap widget */
extern unsigned int D_L01_0025CB9C; /* width of a one-line message */
extern unsigned int D_L01_0025CBA0; /* window height */

extern int HUDHELP_YAdjustHackery__Fv(void);
extern void HUD_ResetHudRenderStates__Fv(void);
extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);

static __inline__ void DrawCap(unsigned int widget, int x, int y)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 1, x, y, 1.0f, D_L01_003A2F30.scaleY, 0.0f, 0xFFFFFFFF, 0.0f);
}

void HUDHELP_Render__Fv(void)
{
    if (D_L01_0025CB7C != 0 && D_L01_003A2F30.id != -1) {
        HUD_BoundingBox16 saved;
        int yAdjust = HUDHELP_YAdjustHackery__Fv();
        int shrink;

        HUD_ResetHudRenderStates__Fv();
        HUD_SetGuWidgetRenderState__Fv();
        HUD_FontSetColor__FUi((D_L01_0025CB80 & 0xFFFFFF) | ((D_L01_0025CB7C * 2 - 1) << 24));
        saved = D_L01_003A2EA8.rect;
        shrink = (int)((float)D_L01_0025CBA0 * (1.0f - D_L01_003A2F30.scaleY)) >> 1;
        D_L01_003A2EA8.rect.bottom += yAdjust - shrink;
        D_L01_003A2EA8.rect.top += yAdjust + shrink;
        if (D_L01_0025CB9C == 0) {
            D_L01_003A2EA8.rect.left = GetCenterX__17HUD_BoundingBox16(&D_L01_003A2F20) - (GetWidth__17HUD_BoundingBox16(&D_L01_003A2F20) >> 1) * D_L01_003A2F30.scaleX;
            D_L01_003A2EA8.rect.right = GetCenterX__17HUD_BoundingBox16(&D_L01_003A2F20) + (GetWidth__17HUD_BoundingBox16(&D_L01_003A2F20) >> 1) * D_L01_003A2F30.scaleX;
            HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A2EA8);
            DrawCap(D_L01_0025CB8C, D_L01_003A2EA8.rect.left, GetCenterY__17HUD_BoundingBox16(&D_L01_003A2F00) + yAdjust);
            DrawCap(D_L01_0025CB90, D_L01_003A2EA8.rect.right - 1, GetCenterY__17HUD_BoundingBox16(&D_L01_003A2F00) + yAdjust);
        } else {
            short center = GetCenterX__17HUD_BoundingBox16(&D_L01_003A2F20);
            int halfWidth = (float)((D_L01_0025CB9C + 16) >> 1) * D_L01_003A2F30.scaleX + 1.0f;

            D_L01_003A2EA8.rect.left = center - halfWidth;
            D_L01_003A2EA8.rect.right = center + halfWidth;
            HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A2EA8);
            DrawCap(D_L01_0025CB8C, D_L01_003A2EA8.rect.left, GetCenterY__17HUD_BoundingBox16(&D_L01_003A2F20) + yAdjust);
            DrawCap(D_L01_0025CB90, D_L01_003A2EA8.rect.right - 1, GetCenterY__17HUD_BoundingBox16(&D_L01_003A2F20) + yAdjust);
        }
        D_L01_003A2EA8.rect = saved;
    }
}
