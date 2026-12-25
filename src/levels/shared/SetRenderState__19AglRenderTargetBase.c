/* SetRenderState__19AglRenderTargetBase -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the target's surface current and clears it unless it is the primary one, then
 * applies the target's viewport and scissor.
 */

typedef struct AglRenderSurface AglRenderSurface;

typedef struct ApeRect {
    unsigned short x;           /* 0x00 */
    unsigned short y;           /* 0x02 */
    unsigned short width;       /* 0x04 */
    unsigned short height;      /* 0x06 */
} ApeRect;

typedef struct AglRenderTargetBase {
    char pad_00[0x40];
    ApeRect viewport;           /* 0x40 */
    ApeRect scissor;            /* 0x48 */
    char pad_50[0x90];
    AglRenderSurface *surface;  /* 0xE0 */
} AglRenderTargetBase;

extern AglRenderSurface *_20AglRenderSurfaceBase$s_pPrimary;
extern void SetRenderTarget__16AglRenderSurfaceb(AglRenderSurface *self, int clear);
extern void SetViewport__16AglRenderSurfaceP7ApeRectT1(AglRenderSurface *self, ApeRect *viewport, ApeRect *scissor);

void SetRenderState__19AglRenderTargetBase(AglRenderTargetBase *self)
{
    if (self->surface != _20AglRenderSurfaceBase$s_pPrimary) {
        SetRenderTarget__16AglRenderSurfaceb(self->surface, 1);
    }
    SetViewport__16AglRenderSurfaceP7ApeRectT1(self->surface, &self->viewport, &self->scissor);
}
