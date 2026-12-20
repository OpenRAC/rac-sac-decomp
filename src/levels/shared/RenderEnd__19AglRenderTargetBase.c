/* RenderEnd__19AglRenderTargetBase -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the current render target: runs the render callbacks around the
 * list processing, resolves the target surface, restores the primary
 * surface as the render target and bumps the render timestamp.
 */

struct AglRenderTargetBase {
    unsigned char pad_00[0xE0];
    void *surface;               /* 0xE0 */
};

extern int _12AglRenderMgr$s_renderTimestamp;
extern void *_12AglRenderMgr$s_pRenderTarget;
extern void *_20AglRenderSurfaceBase$s_pPrimary;

extern void EndRenderTarget__10AglPrimMgr(void);
extern void CallRenderCB__19AglRenderTargetBaseQ219AglRenderTargetBase9ERenderCB();
extern void ProcessLists__12AglRenderMgr();
extern void Resolve__20AglRenderSurfaceBase();
extern void SetRenderTarget__16AglRenderSurfaceb();
extern void ResetRenderState__19AglRenderTargetBase();

void RenderEnd__19AglRenderTargetBase(struct AglRenderTargetBase *self)
{
    EndRenderTarget__10AglPrimMgr();
    CallRenderCB__19AglRenderTargetBaseQ219AglRenderTargetBase9ERenderCB(self, 0);
    ProcessLists__12AglRenderMgr();
    CallRenderCB__19AglRenderTargetBaseQ219AglRenderTargetBase9ERenderCB(self, 1);
    Resolve__20AglRenderSurfaceBase(self->surface);
    SetRenderTarget__16AglRenderSurfaceb(_20AglRenderSurfaceBase$s_pPrimary, 0);
    ResetRenderState__19AglRenderTargetBase(self);
    _12AglRenderMgr$s_pRenderTarget = 0;
    _12AglRenderMgr$s_renderTimestamp = _12AglRenderMgr$s_renderTimestamp + 1;
}
