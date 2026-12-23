/* HUD_RenderAmmoCounter__Fv -- 904 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the ammo counter of the HUD: the weapon experience bar when it is
 * enabled, then the panel, the weapon icon and the "current/maximum" text.
 */

typedef struct HUD_BoundingBox16 {
    int left;                   /* 0x0 */
    int top;                    /* 0x4 */
    int right;                  /* 0x8 */
    int bottom;                 /* 0xC */
} HUD_BoundingBox16;

typedef struct AmmoCounterData {
    unsigned int state;         /* 0x00 */
    char pad_04[0x14];
    unsigned int color;         /* 0x18 */
} AmmoCounterData;

extern AmmoCounterData HUD_AmmoCounterData;
extern int HUD_g_AmmoCounterIcon;
extern int HUD_g_AmmoCounterMax;
extern int HUD_g_AmmoCounterAmmount;
extern float D_L01_0025CDD0;
extern float D_L01_0025CDD4;
extern int D_L01_0025CDE0;
extern char D_L01_0029FB68[];

extern int sprintf(char *out, const char *format, ...);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_SetScissoring__FP17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DisableScissoring__Fv(void);
extern void HUD_DrawParallelogram__FssssssffUiUiUiUif(short left, short top, short right, short bottom, short skewX, short skewY, float scaleX, float scaleY, unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3, float time);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern void HUD_DrawIconSimple__FUiP17HUD_BoundingBox16Ui(unsigned int icon, HUD_BoundingBox16 *box, unsigned int color);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);

static __inline__ void DrawWidget(unsigned int widget)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void HUD_RenderAmmoCounter__Fv(void)
{
    AmmoCounterData *data = &HUD_AmmoCounterData;
    HUD_BoundingBox16 box;
    char text[64];

    switch (data->state) {
    case 2:
    case 3:
    case 5:
    case 8:
        if (HUD_g_AmmoCounterIcon != 0) {
            HUD_SetWidgetVisibility__FUib(0x36E, 1);
            DrawWidget(0x36E);
            if (D_L01_0025CDE0 != 0) {
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x40, &box, 0.0f);
                GetCenterX__17HUD_BoundingBox16(&box);
                GetCenterY__17HUD_BoundingBox16(&box);
                GetWidth__17HUD_BoundingBox16(&box);
                box.right = (float)box.left + (float)GetWidth__17HUD_BoundingBox16(&box) * D_L01_0025CDD0;
                HUD_SetScissoring__FP17HUD_BoundingBox16(&box);
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x42, &box, 0.0f);
                HUD_DrawParallelogram__FssssssffUiUiUiUif(box.left - 1, box.top - 1, box.right + 1, box.bottom + 1, 0, -3, 1.0f, 1.0f, 0xA0202020, 0xA0202020, 0xA0202020, 0xA0202020, 0.0f);
                HUD_DrawParallelogram__FssssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 0, -3, 1.0f, 1.0f, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0.0f);
                if (D_L01_0025CDE0 == 2) {
                    HUD_DrawParallelogram__FssssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 0, -3, 1.0f, 1.0f, 0xFFFDF24D, 0xFFFDF24D, 0xFFFDF24D, 0xFFFDF24D, 0.0f);
                } else {
                    box.right = (float)box.left + (float)GetWidth__17HUD_BoundingBox16(&box) * D_L01_0025CDD4;
                    HUD_DrawParallelogram__FssssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 0, -3, 1.0f, 1.0f, 0xFF09A5D0, 0xFFFBD22D, 0xFF09A5D0, 0xFFFBD22D, 0.0f);
                }
                HUD_DisableScissoring__Fv();
            }
            HUD_SetWidgetVisibility__FUib(0x36E, 0);
            HUD_DrawScreen__FUiUif(0xE, data->color, 0.0f);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x41, &box, 0.0f);
            HUD_DrawIconSimple__FUiP17HUD_BoundingBox16Ui(HUD_g_AmmoCounterIcon, &box, data->color);
            if (HUD_g_AmmoCounterMax > 0) {
                sprintf(text, D_L01_0029FB68, HUD_g_AmmoCounterAmmount, HUD_g_AmmoCounterMax);
                HUD_FontSetColor__FUi(data->color);
                HUD_FontPrintLeftScaled__FssPCcff(0x34, 0x10, text, 0.75f, 0.75f);
            }
        }
        HUD_DisableScissoring__Fv();
        break;
    }
}
