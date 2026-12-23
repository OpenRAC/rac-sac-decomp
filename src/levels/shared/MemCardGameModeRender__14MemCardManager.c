/* MemCardGameModeRender__14MemCardManager -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Renders one frame of the memory card game mode: the camera and the topmost HUD.
 */

typedef struct MemCardManager MemCardManager;

extern void UPDATE_BeginFrame__Fb(unsigned char clear);
extern void CAMERA_CommitToDisplay__Fv(void);
extern void HUD_ResetHudRenderStates__Fv(void);
extern void HUD_RenderTopMost__Fv(void);
extern void HUD_RenderUberTopNoMatterWhat__Fv(void);
extern void SYSTEM_EndFrame__Fv(void);

void MemCardGameModeRender__14MemCardManager(MemCardManager *self)
{
    UPDATE_BeginFrame__Fb(1);
    CAMERA_CommitToDisplay__Fv();
    HUD_ResetHudRenderStates__Fv();
    HUD_RenderTopMost__Fv();
    HUD_RenderUberTopNoMatterWhat__Fv();
    SYSTEM_EndFrame__Fv();
}
