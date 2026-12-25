/* UPDATE_NormalLoop_Render__Fv -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Renders one frame of the normal loop, covering the screen with black while
 * updates are deferred and fading in from black over the first thirty frames.
 * The deferral count is tested once more after its decrement, although it was
 * nonzero before. The results of the rectangle calls are not used.
 * Level 1 clears the screen to its own colour. The clear colour is set to black
 * after the frame begins, although it is already black in the other levels.
 */

extern int G_levelId;
extern unsigned int g_VRAM_ClearColor;
extern unsigned int m_updateDeferFrames;
extern unsigned char G_InQuickSelectUnpause;
extern unsigned int D_L01_0024D624;

extern void UPDATE_BeginFrame__Fb(unsigned char clear);
extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern void SKIN_SetMirrorCull__Fb(int mirrored);
extern void UPDATE_OpenNormalLoopRender__Fv(void);
extern void HUD_ResetHudRenderStates__Fv(void);
extern void HUD_RenderTopMost__Fv(void);
extern void PLAYER_RenderOverlay__Fv(void);
extern void FADEOVERLAY_Render__Fv(void);
extern void HUD_RenderUberTopNoMatterWhat__Fv(void);
extern struct DrawObj *UTIL_DrawFlatShadedRect__FiiUiUiUiUc(
    int x, int y, unsigned int w, unsigned int h, unsigned int color, unsigned char layer);
extern void SYSTEM_EndFrame__Fv(void);

/* Covers the whole screen with black of the given opacity. */
#define COVER_SCREEN(alpha) \
    UTIL_DrawFlatShadedRect__FiiUiUiUiUc(0, 0, 512, 448, (alpha) << 24, 30)

void UPDATE_NormalLoop_Render__Fv(void)
{
    if (G_levelId == 1)
        g_VRAM_ClearColor = 0xCCAA00;
    else
        g_VRAM_ClearColor = 0;
    UPDATE_BeginFrame__Fb(1);
    SKIN_SetMirrorCull__Fb(CHEAT_IsActive__FUi(3));
    g_VRAM_ClearColor = 0;
    UPDATE_OpenNormalLoopRender__Fv();
    HUD_ResetHudRenderStates__Fv();
    HUD_RenderTopMost__Fv();
    PLAYER_RenderOverlay__Fv();
    if (!G_InQuickSelectUnpause)
        FADEOVERLAY_Render__Fv();
    HUD_RenderUberTopNoMatterWhat__Fv();
    if (m_updateDeferFrames != 0) {
        m_updateDeferFrames--;
        if (m_updateDeferFrames != 0xFFFFFFFF)
            COVER_SCREEN(0xFFu);
    }
    if (D_L01_0024D624 < 30)
        COVER_SCREEN((30 - D_L01_0024D624) * 255 / 30);
    SYSTEM_EndFrame__Fv();
}
