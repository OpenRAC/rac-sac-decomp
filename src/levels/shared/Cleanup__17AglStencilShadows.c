/* Cleanup__17AglStencilShadows -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stencil shadow cleanup: runs the base cleanup, restores the z buffer when
 * the z-fail mode is active, then runs the 1-bit alpha or RGB cleanup.
 */

extern unsigned char s_zfailMode;
extern unsigned char s_1bitAlphaMethod;

extern void Cleanup__21AglStencilShadowsBase(void *self);
extern void AglStencilShadows_InvertZBuffer__Fv(void);
extern void Cleanup_1Bit__17AglStencilShadows(void *self);
extern void Cleanup_RGB__17AglStencilShadows(void *self);

void Cleanup__17AglStencilShadows(void *self)
{
    Cleanup__21AglStencilShadowsBase(self);
    if (s_zfailMode)
        AglStencilShadows_InvertZBuffer__Fv();
    if (s_1bitAlphaMethod)
        Cleanup_1Bit__17AglStencilShadows(self);
    else
        Cleanup_RGB__17AglStencilShadows(self);
}
