/* HUD_Render__Fv -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the HUD of the front end: the registered callbacks, the debug screens
 * and the debug tests that are switched on.
 */

typedef struct tCALLBACKQUEUE_DATA tCALLBACKQUEUE_DATA;

extern unsigned char D_FE_000FB478;
extern unsigned char D_FE_000FB640;
extern unsigned char D_FE_000FB654;
extern unsigned char D_FE_000FB655;
extern unsigned char D_FE_000FB656;
extern int D_FE_000FB658;
extern unsigned char HUD_gRenderFont;
extern int HUD_DebugScreenId;
extern tCALLBACKQUEUE_DATA HUD_CallbackQuePreRender[];

extern void HUD_SetRenderDefaults__Fv(void);
extern void CALLBACKQUEUE_Update__FP19tCALLBACKQUEUE_DATA(tCALLBACKQUEUE_DATA *queue);
extern void HUD_DebugScreens_Render__Fv(void);
extern void func_FE_032D60(void);
extern void func_FE_032BA0(void);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern void HUD_ExitHudRenderStates__Fv(void);

void HUD_Render__Fv(void)
{
    if (!D_FE_000FB478)
        return;

    HUD_SetRenderDefaults__Fv();
    CALLBACKQUEUE_Update__FP19tCALLBACKQUEUE_DATA(HUD_CallbackQuePreRender);

    if (D_FE_000FB640) {
        HUD_DebugScreens_Render__Fv();
        return;
    }

    if (D_FE_000FB654)
        func_FE_032D60();
    if (HUD_gRenderFont)
        func_FE_032BA0();
    if (D_FE_000FB655)
        D_FE_000FB655 = 0;
    if (D_FE_000FB656) {
        D_FE_000FB656 = 0;
        D_FE_000FB658 = 120;
    }
    if (D_FE_000FB658)
        D_FE_000FB658--;

    if (HUD_DebugScreenId != 0xFFFFFFFF)
        HUD_DrawScreen__FUiUif(HUD_DebugScreenId, 0xFFFFFFFF, 0.0f);

    HUD_ExitHudRenderStates__Fv();
}
