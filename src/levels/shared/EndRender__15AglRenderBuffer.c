/* EndRender__15AglRenderBuffer -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern int _15AglRenderBuffer$s_renderBuf;

void EndRender__15AglRenderBuffer(void)
{
    _15AglRenderBuffer$s_renderBuf ^= 1;
}
