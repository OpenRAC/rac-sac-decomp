/* HUD_RenderHealthNormal__FP22HUD_MainHudElementData -- 1276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the health bar with its frame, the experience bar under it and, when there is an active
 * player, the two health numbers.
 *
 * Without effect: the share of experience is tested against its range from 0 to 1 and nothing is
 * done with the answer, so the compiler removes the test. It only shows in the order of the code
 * around it: the call behind the division is prepared after the loads in front of it, and the
 * constant 0.0 has one use more than the 1.0 and so takes the first of the two registers.
 * The widget is shown, drawn and hidden again.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct HUD_MainHudElementData {
    char pad_00[0x18];
    unsigned int color;             /* 0x18 */
} HUD_MainHudElementData;

extern float HUD_g_CurrentHealth;
extern float HUD_g_CurrentMaxHealth;
extern int HUD_g_minExp;
extern int HUD_g_maxExp;
extern int HUD_g_currentExp;
extern void *g_pActivePlayer;
extern const char D_L01_0029FB68[];

extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float z);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float z);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char a, int b, int c, float sx, float sy,
    float z, unsigned int color, float w);
struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short x0, short y0, short x1, short y1, float sx, float sy,
    unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float z);
extern float ceilf(float value);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern int sprintf(char *dst, const char *format, ...);

/* Draws a widget at its own place and size. */
static __inline__ void DrawWidget(unsigned int widget, unsigned int color)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 0, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void HUD_RenderHealthNormal__FP22HUD_MainHudElementData(HUD_MainHudElementData *self)
{
    HUD_BoundingBox16 rect;
    HUD_BoundingBox16 bar;
    char text[64];
    unsigned int current;
    unsigned int total;
    int filled;
    int right;
    float ratio;
    float share;

    HUD_SetWidgetVisibility__FUib(0x36A, 1);
    DrawWidget(0x36A, 0xFFFFFFFF);
    HUD_SetWidgetVisibility__FUib(0x36A, 0);
    HUD_DrawScreen__FUiUif(0xD, 0xFFFFFFFF, 0.0f);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x3E, &rect, 0.0f);
    DrawWidget(0x3E, self->color);
    HUD_DrawRectangleSimpleArea__FssssUi(rect.left - 1, rect.top - 1, rect.right + 1, rect.bottom + 2, 0xA0202020);
    HUD_DrawRectangleSimpleArea__FssssUi(rect.left, rect.top, rect.right, rect.bottom, 0xFF000000);

    current = (int)ceilf(HUD_g_CurrentHealth);
    total = (int)ceilf(HUD_g_CurrentMaxHealth);
    ratio = (float)current / (float)total;
    if (ratio > 100.0f)
        ratio = 100.0f;
    filled = (int)(ratio * (float)(GetWidth__17HUD_BoundingBox16(&rect) - 2));
    if (HUD_g_CurrentHealth > 0.0f && filled < 2)
        filled = 2;

    HUD_DrawRectangleArea__FssssffUiUiUiUif(rect.left + 1, rect.top, rect.left + filled, rect.bottom, 1.0f, 1.0f,
        0xFFFFFFFF, 0xFFFBD22D, 0xFFFFFFFF, 0xFFFBD22D, 0.0f);
    if (HUD_g_CurrentMaxHealth < 100.0f)
        HUD_DrawRectangleSimpleArea__FssssUi(rect.left + filled, rect.top, rect.right, rect.bottom, 0x20000000);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x3D, &bar, 0.0f);
    HUD_DrawRectangleSimpleArea__FssssUi(bar.left - 1, bar.top - 1, bar.right + 1, bar.bottom + 2, 0xA0202020);
    HUD_DrawRectangleSimpleArea__FssssUi(bar.left, bar.top, bar.right, bar.bottom, 0x80000000);
    share = (float)(HUD_g_currentExp - HUD_g_minExp) / ((float)(HUD_g_maxExp - HUD_g_minExp) + 0.0001f);
    if (share < 0.0f || share > 1.0f) {
        /* nothing is done with a share out of range */
    }
    right = bar.left + (short)((float)GetWidth__17HUD_BoundingBox16(&bar) * share);
    bar.right = (bar.left == right) ? right + 2 : right;
    HUD_DrawRectangleArea__FssssffUiUiUiUif(bar.left + 1, bar.top, bar.right - 1, bar.bottom, 1.0f, 1.0f,
        0xC0FFFFFF, 0xC0FFFFFF, 0xC0FFFFFF, 0xC0FFFFFF, 0.0f);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x3F, &rect, 0.0f);
    if (g_pActivePlayer != 0) {
        sprintf(text, D_L01_0029FB68, current, total);
        HUD_FontSetColor__FUi(self->color);
        HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&rect), rect.bottom, text);
    }
}
