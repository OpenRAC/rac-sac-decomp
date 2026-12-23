/* HUD_RenderAmmoCounter_R__Fv -- 824 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the right ammo counter: the experience bar of the weapon when it is shown, the
 * frame, the weapon icon and the "amount/maximum" text.
 */

typedef struct HUD_BoundingBox16 {
    int left;   /* 0x0 */
    int top;    /* 0x4 */
    int right;  /* 0x8 */
    int bottom; /* 0xC */
} HUD_BoundingBox16;

typedef struct AmmoCounterData {
    unsigned int state;  /* 0x00 */
    char pad_04[0x14];
    unsigned int color;  /* 0x18 */
} AmmoCounterData;

extern AmmoCounterData HUD_AmmoCounterData_R;
extern unsigned int HUD_g_AmmoCounterIcon_R;
extern int HUD_g_AmmoCounterMax_R;
extern int HUD_g_AmmoCounterAmmount_R;
extern int D_L01_0025CDE4;   /* 0: no bar, 2: full bar */
extern float D_L01_0025CDD8; /* visible part of the bar */
extern float D_L01_0025CDDC; /* filled part of the bar */
extern char D_L01_0029FB68[]; /* "%d/%d" */

extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_SetScissoring__FP17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DisableScissoring__Fv(void);
extern void HUD_DrawParallelogram__FssssssffUiUiUiUif(short x0, short y0, short x1, short y1, short slantTop, short slantBottom, float scaleX, float scaleY, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float time);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern void HUD_DrawIconSimple__FUissUsUsUi(unsigned int icon, short x, short y, unsigned short w, unsigned short h, unsigned int color);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintRightScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);

void HUD_RenderAmmoCounter_R__Fv(void)
{
    HUD_BoundingBox16 box;
    char text[64];
    AmmoCounterData *data = &HUD_AmmoCounterData_R;

    switch (data->state) {
    case 2:
    case 3:
    case 5:
    case 8:
        if (HUD_g_AmmoCounterIcon_R != 0) {
            if (D_L01_0025CDE4 != 0) {
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x43, &box, 0.0f);
                GetCenterX__17HUD_BoundingBox16(&box);
                GetCenterY__17HUD_BoundingBox16(&box);
                GetWidth__17HUD_BoundingBox16(&box);
                box.left = box.right - GetWidth__17HUD_BoundingBox16(&box) * D_L01_0025CDD8;
                HUD_SetScissoring__FP17HUD_BoundingBox16(&box);

                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x44, &box, 0.0f);
                HUD_DrawParallelogram__FssssssffUiUiUiUif(box.left - 1, box.top - 1, box.right + 1, box.bottom + 1, 0, -3, 1.0f, 1.0f, 0xA0202020, 0xA0202020, 0xA0202020, 0xA0202020, 0.0f);
                HUD_DrawParallelogram__FssssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 0, -3, 1.0f, 1.0f, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0.0f);
                if (D_L01_0025CDE4 == 2) {
                    HUD_DrawParallelogram__FssssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 0, 3, 1.0f, 1.0f, 0xFFFDF24D, 0xFFFDF24D, 0xFFFDF24D, 0xFFFDF24D, 0.0f);
                } else {
                    box.left = box.right - GetWidth__17HUD_BoundingBox16(&box) * D_L01_0025CDDC;
                    HUD_DrawParallelogram__FssssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 0, 3, 1.0f, 1.0f, 0xFF09A5D0, 0xFFFBD22D, 0xFF09A5D0, 0xFFFBD22D, 0.0f);
                }
                HUD_DisableScissoring__Fv();
            }
            HUD_DrawScreen__FUiUif(15, data->color, 0.0f);
            HUD_DrawIconSimple__FUissUsUsUi(HUD_g_AmmoCounterIcon_R, 458, 18, 22, 22, data->color);
            if (HUD_g_AmmoCounterMax_R > 0) {
                sprintf(text, D_L01_0029FB68, HUD_g_AmmoCounterAmmount_R, HUD_g_AmmoCounterMax_R);
                HUD_FontSetColor__FUi(data->color);
                HUD_FontPrintRightScaled__FssPCcff(428, 16, text, 0.75f, 0.75f);
            }
        }
        HUD_DisableScissoring__Fv();
        break;
    }
}
