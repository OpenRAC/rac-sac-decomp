/* func_FE_008048 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Renders one frame of the level start-up screen with the fade overlay.
 */

extern void UPDATE_BeginFrame__Fb(unsigned char clear);
extern void LEVELSTARTUP_Core_Render__Fv(void);
extern void FADEOVERLAY_Render__Fv(void);
extern void HUD_ResetHudRenderStates__Fv(void);
extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void SYSTEM_EndFrame__Fv(void);

void func_FE_008048(void)
{
    UPDATE_BeginFrame__Fb(1);
    LEVELSTARTUP_Core_Render__Fv();
    FADEOVERLAY_Render__Fv();
    HUD_ResetHudRenderStates__Fv();
    HUD_SetGuWidgetRenderState__Fv();
    SYSTEM_EndFrame__Fv();
}
