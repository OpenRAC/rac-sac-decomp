/* ResetRenderState__19AglRenderTargetBase -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores the default viewport and scissor of the primary surface.
 */

typedef struct AglRenderTargetBase AglRenderTargetBase;
typedef struct AglRenderSurface AglRenderSurface;
typedef struct ApeRect ApeRect;

extern AglRenderSurface *_20AglRenderSurfaceBase$s_pPrimary;
extern void SetViewport__16AglRenderSurfaceP7ApeRectT1(AglRenderSurface *self, ApeRect *viewport, ApeRect *scissor);

void ResetRenderState__19AglRenderTargetBase(AglRenderTargetBase *self)
{
    SetViewport__16AglRenderSurfaceP7ApeRectT1(_20AglRenderSurfaceBase$s_pPrimary, 0, 0);
}
