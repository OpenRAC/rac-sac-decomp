/* EndRender__3Agl -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the render pass: clears the texture samplers and vertex and index
 * buffers, ends the primitive and render managers, then flushes deferred
 * destruction and resets the material animation time delta.
 */

extern void EndRender__10AglPrimMgr(void);
extern void EndRender__12AglRenderMgr(void);
extern void agxTextureSamplerClear__Fi(int stage);
extern void agxVertexBufferClear__Fv(void);
extern void agxIndexBufferClear__Fv(void);
extern void _EndRender__3Agl(void);
extern void Flush__25AglDeferredDestructionMgr(void);
extern char D_FE_00225390;
extern float _18AglMaterialAnimMgr$s_timeDelta;

void EndRender__3Agl(void)
{
    EndRender__10AglPrimMgr();
    EndRender__12AglRenderMgr();
    agxTextureSamplerClear__Fi(0);
    agxTextureSamplerClear__Fi(1);
    agxTextureSamplerClear__Fi(2);
    agxTextureSamplerClear__Fi(3);
    agxTextureSamplerClear__Fi(4);
    agxTextureSamplerClear__Fi(5);
    agxTextureSamplerClear__Fi(6);
    agxTextureSamplerClear__Fi(7);
    agxVertexBufferClear__Fv();
    agxIndexBufferClear__Fv();
    _EndRender__3Agl();
    D_FE_00225390 = 0;
    Flush__25AglDeferredDestructionMgr();
    _18AglMaterialAnimMgr$s_timeDelta = 0.0f;
}
