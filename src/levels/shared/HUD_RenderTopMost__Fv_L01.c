/* HUD_RenderTopMost__Fv -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the HUD layers above the rest: dialogs, the memory card panel in its
 * game mode and the prompt queue.
 */

extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern void HUDDIAG_Render__Fv(void);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void HUDMEMCARD_Render__Fv(void);
extern void HUDPROMQ_Render__Fv(void);

void HUD_RenderTopMost__Fv(void)
{
    HUD_SetGuWidgetRenderState__Fv();
    HUD_SetUseEncodedTextColorTo__Fb(1);
    HUDDIAG_Render__Fv();
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        HUDMEMCARD_Render__Fv();
    }
    HUDPROMQ_Render__Fv();
}
