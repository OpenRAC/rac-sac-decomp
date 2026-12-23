/* InitSurfaces__14AglPostProcMgr -- 964 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Describes the five surfaces of the post-processing effects: the frame buffer
 * itself, then four smaller ones, each half the size of the one before, which
 * share two areas of video memory.
 */

typedef struct Surface {
    unsigned int base;                      /* 0x00, in words */
    unsigned int width;                     /* 0x04 */
    unsigned int height;                    /* 0x08 */
    unsigned int bitsPerPixel;              /* 0x0C */
    unsigned int bytesPerPixel;             /* 0x10 */
    unsigned int size;                      /* 0x14, in words */
    unsigned int format;                    /* 0x18 */
} Surface;

typedef struct PlatformGlobals {
    char pad_000[0x370];
    Surface surf370;                        /* 0x370 */
    Surface surf38C;                        /* 0x38C */
    char pad_3A8[0x3C4 - 0x3A8];
    unsigned int freeBase;                  /* 0x3C4, in words */
    char pad_3C8[0x428 - 0x3C8];
    unsigned char field_428;                /* 0x428 */
} PlatformGlobals;

typedef struct AglGlobals {
    char pad_00[4];
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} AglGlobals;

extern PlatformGlobals gplatformGlobals;
extern AglGlobals gaglGlobals;
extern Surface _14AglPostProcMgr$s_fxSurf[5];
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);

static __inline__ unsigned int GetAddress(const Surface *surface)
{
    return surface->base << 2;
}

static __inline__ unsigned int InitSurface(Surface *surface, unsigned int address, unsigned int width,
                                           unsigned int height, unsigned int format)
{
    unsigned int size;

    switch (format) {
    case 0x00:
    case 0x30:
        surface->bitsPerPixel = 32;
        surface->bytesPerPixel = 4;
        break;
    case 0x01:
    case 0x31:
        surface->bitsPerPixel = 24;
        surface->bytesPerPixel = 4;
        break;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        surface->bitsPerPixel = 16;
        surface->bytesPerPixel = 2;
        break;
    }
    surface->format = format;
    surface->width = width;
    surface->height = height;
    size = ApeAlign__H1ZUi_X01Ui_X01(ApeAlign__H1ZUi_X01Ui_X01(width, 64) * ApeAlign__H1ZUi_X01Ui_X01(height, 64)
                                         * surface->bytesPerPixel, 0x2000);
    surface->size = size >> 2;
    surface->base = address >> 2;
    return address + size;
}

static __inline__ const Surface *GetFrameSurface(const PlatformGlobals *globals)
{
    return !globals->field_428 ? &globals->surf370 : &globals->surf38C;
}

void InitSurfaces__14AglPostProcMgr(void)
{
    unsigned int address;
    unsigned int next;

    _14AglPostProcMgr$s_fxSurf[0] = *GetFrameSurface(&gplatformGlobals);
    _14AglPostProcMgr$s_fxSurf[0].width = gaglGlobals.width;
    _14AglPostProcMgr$s_fxSurf[0].height = gaglGlobals.height;
    address = gplatformGlobals.freeBase << 2;
    next = InitSurface(&_14AglPostProcMgr$s_fxSurf[1], address, _14AglPostProcMgr$s_fxSurf[0].width >> 1,
                          _14AglPostProcMgr$s_fxSurf[0].height >> 1, gplatformGlobals.surf370.format);
    InitSurface(&_14AglPostProcMgr$s_fxSurf[2], next, _14AglPostProcMgr$s_fxSurf[1].width >> 1,
                _14AglPostProcMgr$s_fxSurf[1].height >> 1, gplatformGlobals.surf370.format);
    InitSurface(&_14AglPostProcMgr$s_fxSurf[3], GetAddress(&_14AglPostProcMgr$s_fxSurf[1]),
                _14AglPostProcMgr$s_fxSurf[2].width >> 1, _14AglPostProcMgr$s_fxSurf[2].height >> 1,
                gplatformGlobals.surf370.format);
    InitSurface(&_14AglPostProcMgr$s_fxSurf[4], GetAddress(&_14AglPostProcMgr$s_fxSurf[2]),
                _14AglPostProcMgr$s_fxSurf[3].width >> 1, _14AglPostProcMgr$s_fxSurf[3].height >> 1,
                gplatformGlobals.surf370.format);
}
