/* SetRenderTarget__16AglRenderSurfaceb -- 176 bytes. FE.REL 0x085FE8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x64; 3 of 44 words differ.
 * Everything up to the clear branch matches. Inside the branch, retail
 * loads the alpha constant into the branch delay slot and places the zero
 * stencil argument after the colour byte loads, while the compiled code
 * puts the zero in the delay slot and loads the constant later. This is
 * purely an instruction scheduling mismatch around the clear-colour
 * expression.
 *
 * Binds the surface's current render target, colour write mask, depth
 * buffer and viewport, and when the flag is set clears the target to the
 * surface's clear colour with full alpha, unit depth and zero stencil.
 *
 * Reopen with the clear colour built in a separate local before the if
 * (alpha constant OR-ed first, then the channels) or with the stencil zero
 * passed through a named zero local, so the scheduler sees the constant and
 * the stencil argument in a different order than in the single inline
 * expression used here.
 */
typedef struct AgxSurface AgxSurface;

typedef struct AglRenderSurface {
    AgxSurface *renderTarget[2];   /* 0x00 */
    AgxSurface *depthStencil;      /* 0x08 */
    char pad_0C[4];                /* 0x0C */
    unsigned char clearR;          /* 0x10 */
    unsigned char clearG;          /* 0x11 */
    unsigned char clearB;          /* 0x12 */
    char pad_13[9];                /* 0x13..0x1B */
    int clearMask;                 /* 0x1C */
    int colorWriteMask;            /* 0x20 */
    int targetIndex;               /* 0x24 */
} AglRenderSurface;

extern void agxSurfaceSetRenderTarget__FP11_AgxSurfaceUi(AgxSurface *surface, unsigned int level);
extern void agxSetColorWrite__FUi12AgxWriteMask(unsigned int zero, int mask);
extern void agxSurfaceSetDepthStencil__FP11_AgxSurface(AgxSurface *surface);
extern void agxSetZTest__F10AgxCmpMode(int mode);
extern void SetViewport__16AglRenderSurfaceP7ApeRectT1(AglRenderSurface *self, void *rect, void *rect2);
extern void agxSurfaceClear__F19AgxSurfaceClearMaskUifUi(int mask, unsigned int color, float depth,
                                                       unsigned int stencil);

void SetRenderTarget__16AglRenderSurfaceb(AglRenderSurface *self, int enable)
{
    agxSurfaceSetRenderTarget__FP11_AgxSurfaceUi(self->renderTarget[self->targetIndex & 1], 0);
    agxSetColorWrite__FUi12AgxWriteMask(0, self->colorWriteMask);
    agxSurfaceSetDepthStencil__FP11_AgxSurface(self->depthStencil);
    agxSetZTest__F10AgxCmpMode(2);
    SetViewport__16AglRenderSurfaceP7ApeRectT1(self, 0, 0);

    if (enable) {
        agxSurfaceClear__F19AgxSurfaceClearMaskUifUi(
            self->clearMask,
            self->clearB | (self->clearG << 8) | (self->clearR << 16) | 0xFF000000,
            1.0f, 0);
    }
}
