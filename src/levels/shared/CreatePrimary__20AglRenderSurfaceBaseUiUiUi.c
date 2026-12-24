/* CreatePrimary__20AglRenderSurfaceBaseUiUiUi -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the primary render surface once, with its depth and colour buffers
 * when it owns them, and picks its default clear flags. The address of the
 * colour array is tested as the original does.
 */

typedef struct AgxSurface AgxSurface;
typedef struct AglTexture AglTexture;

#define SURFACE_HAS_DEPTH (1L << 35)
#define SURFACE_HAS_COLOUR (1L << 36)
#define SURFACE_OWNS_BUFFERS (1L << 37)
#define SURFACE_COLOUR_COUNT(state) ((unsigned int)((state) >> 33) & 3)

typedef struct AglRenderSurfaceBase {
    AgxSurface *colour[2];              /* 0x00 */
    AgxSurface *depth;                  /* 0x08 */
    AglTexture *texture;                /* 0x0C */
    char pad_10[0xC];
    unsigned int clearFlags;            /* 0x1C */
    unsigned long state;                /* 0x20 */
    unsigned int width;                 /* 0x28 */
    unsigned int height;                /* 0x2C */
    char pad_30[0x40];
} AglRenderSurfaceBase;

struct PrimarySurface {
    AglRenderSurfaceBase *surface;
};

extern struct PrimarySurface _20AglRenderSurfaceBase$s_pPrimary;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *__20AglRenderSurfaceBase(void *self);
extern void ResetPrimary__20AglRenderSurfaceBaseUiUiUi(unsigned int width, unsigned int height, unsigned int flags);
extern void agxSurfaceCreateDepthStencil__FRP11_AgxSurfaceUiUi16AgxTextureFormat18AgxMultiSampleType(
    AgxSurface **out, unsigned int width, unsigned int height, int format, int multiSample);
extern void agxSurfaceCreate__FRP11_AgxSurfaceUiUi16AgxTextureFormat18AgxMultiSampleType(
    AgxSurface **out, unsigned int width, unsigned int height, int format, int multiSample);

static __inline__ void SetDefaultClear(AglRenderSurfaceBase *self)
{
    if (self->state & SURFACE_HAS_DEPTH) {
        if (self->colour) {
            self->clearFlags = 9;
        } else {
            self->clearFlags = 7;
        }
    } else if (self->colour) {
        self->clearFlags = 5;
    }
}

static __inline__ AglRenderSurfaceBase *Construct(void *memory)
{
    __20AglRenderSurfaceBase(memory);
    return memory;
}

void CreatePrimary__20AglRenderSurfaceBaseUiUiUi(unsigned int width, unsigned int height, unsigned int flags)
{
    AglRenderSurfaceBase *surface;
    unsigned int i;

    if (_20AglRenderSurfaceBase$s_pPrimary.surface == 0) {
        surface = Construct(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglRenderSurfaceBase), 0, 0x10));
        _20AglRenderSurfaceBase$s_pPrimary.surface = surface;
        ResetPrimary__20AglRenderSurfaceBaseUiUiUi(width, height, flags);
        if (surface->state & SURFACE_OWNS_BUFFERS) {
            if ((surface->state & SURFACE_HAS_DEPTH) && !(flags & 2)) {
                agxSurfaceCreateDepthStencil__FRP11_AgxSurfaceUiUi16AgxTextureFormat18AgxMultiSampleType(
                    &surface->depth, width, height, 4, 0);
            }
            if ((surface->state & SURFACE_HAS_COLOUR) && !(flags & 2)) {
                for (i = 0; i < SURFACE_COLOUR_COUNT(surface->state); i++) {
                    agxSurfaceCreate__FRP11_AgxSurfaceUiUi16AgxTextureFormat18AgxMultiSampleType(
                        &surface->colour[i], width, height, 1, 0);
                }
            }
        }
        SetDefaultClear(surface);
    }
}
