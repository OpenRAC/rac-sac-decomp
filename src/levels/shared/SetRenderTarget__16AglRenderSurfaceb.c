/* SetRenderTarget__16AglRenderSurfaceb -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the surface the current render target, resets the depth test and the
 * viewport, and clears it when asked to.
 */

typedef struct AgxSurface AgxSurface;

typedef struct AglRenderSurface {
    AgxSurface *colorSurfaces[2];           /* 0x00 */
    AgxSurface *depthSurface;               /* 0x08 */
    char pad_0C[0x10 - 0x0C];
    unsigned char clearRed;                 /* 0x10 */
    unsigned char clearGreen;               /* 0x11 */
    unsigned char clearBlue;                /* 0x12 */
    unsigned char clearAlpha;               /* 0x13 */
    char pad_14[0x1C - 0x14];
    int clearMask;                          /* 0x1C */
    unsigned int writeMask;                 /* 0x20 */
    unsigned int current : 1;               /* 0x24 */
} AglRenderSurface;

extern void agxSurfaceSetRenderTarget__FP11_AgxSurfaceUi(AgxSurface *surface, unsigned int index);
extern void agxSetColorWrite__FUi12AgxWriteMask(unsigned int index, unsigned int mask);
extern void agxSurfaceSetDepthStencil__FP11_AgxSurface(AgxSurface *surface);
extern void agxSetZTest__F10AgxCmpMode(int mode);
extern void SetViewport__16AglRenderSurfaceP7ApeRectT1(AglRenderSurface *self, void *viewport, void *scissor);
extern void agxSurfaceClear__F19AgxSurfaceClearMaskUifUi(int mask, unsigned int color, float depth,
                                                         unsigned int stencil);

void SetRenderTarget__16AglRenderSurfaceb(AglRenderSurface *self, int clear)
{
    agxSurfaceSetRenderTarget__FP11_AgxSurfaceUi(self->colorSurfaces[self->current], 0);
    agxSetColorWrite__FUi12AgxWriteMask(0, self->writeMask);
    agxSurfaceSetDepthStencil__FP11_AgxSurface(self->depthSurface);
    agxSetZTest__F10AgxCmpMode(2);
    SetViewport__16AglRenderSurfaceP7ApeRectT1(self, 0, 0);
    if (clear) {
        int color = self->clearBlue | (self->clearGreen << 8) | (self->clearRed << 16);

        agxSurfaceClear__F19AgxSurfaceClearMaskUifUi(self->clearMask, color | (0xFF << 24), 1.0f, 0);
    }
}
