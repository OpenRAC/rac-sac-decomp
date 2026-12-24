/* ResetPrimary__20AglRenderSurfaceBaseUiUiUi -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the buffer flags and the size of the primary render surface.
 */

typedef struct AgxSurface AgxSurface;
typedef struct AglTexture AglTexture;

typedef struct AglRenderSurfaceBase {
    AgxSurface *colour[2];              /* 0x00 */
    AgxSurface *depth;                  /* 0x08 */
    AglTexture *texture;                /* 0x0C */
    char pad_10[0xC];
    unsigned int clearFlags;            /* 0x1C */
    unsigned long unk_20 : 32;          /* 0x20 */
    unsigned long unk_24 : 1;           /* 0x24 */
    unsigned long colourCount : 2;
    unsigned long hasDepth : 1;
    unsigned long hasColour : 1;
    unsigned long ownsSurfaces : 1;
    unsigned long unk_24_6 : 26;
    unsigned int width;                 /* 0x28 */
    unsigned int height;                /* 0x2C */
    char pad_30[0x40];
} AglRenderSurfaceBase;

struct PrimarySurface {
    AglRenderSurfaceBase *surface;
};

extern struct PrimarySurface _20AglRenderSurfaceBase$s_pPrimary;

void ResetPrimary__20AglRenderSurfaceBaseUiUiUi(unsigned int width, unsigned int height, unsigned int flags)
{
    _20AglRenderSurfaceBase$s_pPrimary.surface->unk_24 = 0;
    _20AglRenderSurfaceBase$s_pPrimary.surface->colourCount = (flags & 4) ? 2 : 1;
    _20AglRenderSurfaceBase$s_pPrimary.surface->hasDepth = (flags & 0x10) != 0;
    _20AglRenderSurfaceBase$s_pPrimary.surface->hasColour = (flags & 8) != 0;
    _20AglRenderSurfaceBase$s_pPrimary.surface->ownsSurfaces = (flags & 1) != 0;
    _20AglRenderSurfaceBase$s_pPrimary.surface->width = width;
    _20AglRenderSurfaceBase$s_pPrimary.surface->height = height;
}
