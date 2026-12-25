/* UPDATE_NormalLoop_Render__Fv -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Renders one frame of the normal loop, covering the screen with black while
 * updates are deferred and fading in from black over the first thirty frames.
 * The deferral count is tested once more after its decrement, although it was
 * nonzero before. The results of the rectangle calls are not used.
 * The clear colour is set to black twice, before and after the frame begins.
 */

extern unsigned int g_VRAM_ClearColor;
extern unsigned int m_updateDeferFrames;
extern unsigned int D_FE_000F04B4;

extern void UPDATE_BeginFrame__Fb(unsigned char clear);
extern void UPDATE_OpenNormalLoopRender__Fv(void);
extern void HUD_ResetHudRenderStates__Fv(void);
extern void HUD_RenderTopMost__Fv(void);
extern void HUD_RenderUberTopNoMatterWhat__Fv(void);
extern struct DrawObj *UTIL_DrawFlatShadedRect__FiiUiUiUiUc(
    int x, int y, unsigned int w, unsigned int h, unsigned int color, unsigned char layer);
extern void SYSTEM_EndFrame__Fv(void);

/* Covers the whole screen with black of the given opacity. */
#define COVER_SCREEN(alpha) \
    UTIL_DrawFlatShadedRect__FiiUiUiUiUc(0, 0, 512, 448, (alpha) << 24, 30)

void UPDATE_NormalLoop_Render__Fv(void)
{
    g_VRAM_ClearColor = 0;
    UPDATE_BeginFrame__Fb(1);
    g_VRAM_ClearColor = 0;
    UPDATE_OpenNormalLoopRender__Fv();
    HUD_ResetHudRenderStates__Fv();
    HUD_RenderTopMost__Fv();
    HUD_RenderUberTopNoMatterWhat__Fv();
    if (m_updateDeferFrames != 0) {
        m_updateDeferFrames--;
        if (m_updateDeferFrames != 0xFFFFFFFF)
            COVER_SCREEN(0xFFu);
    }
    if (D_FE_000F04B4 < 30)
        COVER_SCREEN((30 - D_FE_000F04B4) * 255 / 30);
    SYSTEM_EndFrame__Fv();
}
