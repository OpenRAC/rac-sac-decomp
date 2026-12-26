/* RenderScreenBase__Fv -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the pause screen's background, its centered title and the pause menu.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct tPAUSEMENU tPAUSEMENU;

extern tPAUSEMENU D_L01_003A6350;

extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void HUD_DisableScissoring__Fv(void);

void RenderScreenBase__Fv(void)
{
    HUD_BoundingBox16 box;
    short x;
    short y;

    HUD_SetGuWidgetRenderState__Fv();
    HUD_DrawScreen__FUiUif(0x1F, 0xFFFFFFFF, 0.0f);
    HUD_FontSetColor__FUi(0xFFFFAAAA);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xD4, &box, 0.0f);
    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = GetCenterY__17HUD_BoundingBox16(&box);
    HUD_FontPrintCenter__FssPCc(x, y, GetStr__Fi(0x1629));
    PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_003A6350);
    HUD_DisableScissoring__Fv();
}
