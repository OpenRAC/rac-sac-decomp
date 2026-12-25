/* HUD_RenderUberTopNoMatterWhat__Fv -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the HUD layers that are always on top: the memory card panel in its game
 * mode and the prompt queue, then the panel once more while a prompt shows.
 */

extern void HUD_SetGuWidgetRenderState__Fv(void);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void HUDMEMCARD_Render__Fv(void);
extern void HUDPROMQ_Render__Fv(void);
extern int HUDPROMQ_IsShowing__Fv(void);

void HUD_RenderUberTopNoMatterWhat__Fv(void)
{
    HUD_SetGuWidgetRenderState__Fv();
    HUD_SetUseEncodedTextColorTo__Fb(1);
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        HUDMEMCARD_Render__Fv();
    }
    HUDPROMQ_Render__Fv();
    if (HUDPROMQ_IsShowing__Fv()) {
        HUDMEMCARD_Render__Fv();
    }
}
