/* Create__20AglRenderSurfaceBasePP11_AgxSurfaceT1P10AglTexture -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a render surface over existing colour and depth buffers, sized
 * after the texture, and picks its default clear flags. The address of the
 * colour array is tested as the original does.
 */

typedef struct AgxSurface AgxSurface;

typedef struct AglTexture {
    char pad_00[0x34];
    unsigned short width;               /* 0x34 */
    unsigned short height;              /* 0x36 */
} AglTexture;

#define SURFACE_HAS_DEPTH (1L << 35)

typedef struct AglRenderSurfaceBase {
    AgxSurface *colour[2];              /* 0x00 */
    AgxSurface *depth;                  /* 0x08 */
    AglTexture *texture;                /* 0x0C */
    char pad_10[0xC];
    unsigned int clearFlags;            /* 0x1C */
    union {
        unsigned long word;
        struct {
            unsigned long unk_20 : 32;          /* 0x20 */
            unsigned long unk_24 : 1;           /* 0x24 */
            unsigned long colourCount : 2;
            unsigned long hasDepth : 1;
            unsigned long hasColour : 1;
            unsigned long ownsSurfaces : 1;
            unsigned long unk_24_6 : 26;
        } bits;
    } state;                            /* 0x20 */
    unsigned int width;                 /* 0x28 */
    unsigned int height;                /* 0x2C */
    char pad_30[0x40];
} AglRenderSurfaceBase;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *__20AglRenderSurfaceBase(void *self);

static __inline__ void SetDefaultClear(AglRenderSurfaceBase *self)
{
    if (self->state.word & SURFACE_HAS_DEPTH) {
        if (self->colour) {
            self->clearFlags = 9;
        } else {
            self->clearFlags = 7;
        }
    } else if (self->colour) {
        self->clearFlags = 5;
    }
}

AglRenderSurfaceBase *Create__20AglRenderSurfaceBasePP11_AgxSurfaceT1P10AglTexture(AgxSurface **colour,
                                                                                  AgxSurface **depth,
                                                                                  AglTexture *texture)
{
    AglRenderSurfaceBase *surface = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglRenderSurfaceBase), 0, 0x10);

    __20AglRenderSurfaceBase(surface);
    surface->state.bits.unk_24 = 0;
    surface->state.bits.colourCount = 1;
    surface->state.bits.hasDepth = depth != 0;
    surface->state.bits.hasColour = colour != 0;
    surface->state.bits.ownsSurfaces = 0;
    surface->width = texture->width;
    surface->height = texture->height;
    surface->texture = texture;
    if (depth) {
        surface->depth = *depth;
    }
    if (colour) {
        surface->colour[0] = *colour;
    }
    SetDefaultClear(surface);
    return surface;
}
