/* BeginRender__12AglRenderMgr -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the timestamp of the previous frame and starts a pass on the
 * render buffer.
 */

extern int _12AglRenderMgr$s_renderTimestamp;
extern int _12AglRenderMgr$s_prevRenderTimestamp;
extern void BeginRender__15AglRenderBuffer(void);

void BeginRender__12AglRenderMgr(void)
{
    _12AglRenderMgr$s_prevRenderTimestamp = _12AglRenderMgr$s_renderTimestamp;
    BeginRender__15AglRenderBuffer();
}
