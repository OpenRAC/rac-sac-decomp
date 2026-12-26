/* aglPs2CreatePrimaryRenderTarget__Fv -- 808 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the primary render surface and lays out its colour, depth and work
 * buffers one after the other in video memory.
 */

typedef struct AglGlobals {
    char pad_00[4];
    unsigned short width;   /* 0x04 */
    unsigned short height;  /* 0x06 */
} AglGlobals;

typedef struct AglPs2VramBuf {
    unsigned int base;           /* 0x00 in words */
    unsigned int width;          /* 0x04 */
    unsigned int height;         /* 0x08 */
    unsigned int bitsPerPixel;   /* 0x0C */
    unsigned int bytesPerPixel;  /* 0x10 */
    unsigned int size;           /* 0x14 in words */
    unsigned int format;         /* 0x18 */
} AglPs2VramBuf;

typedef struct PlatformGlobals {
    char pad_000[0x330];
    unsigned int colorFormat;  /* 0x330 */
    char pad_334[4];
    unsigned int depthFormat;  /* 0x338 */
    char pad_33C[0x34];
    AglPs2VramBuf buffers[4];  /* 0x370 */
} PlatformGlobals;

extern AglGlobals gaglGlobals;
extern PlatformGlobals gplatformGlobals;
extern unsigned int D_FE_00226900;  /* first free word after the render targets */

extern void CreatePrimary__16AglRenderSurfaceUiUiUi(unsigned int width, unsigned int height, unsigned int format);
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern void func_FE_081CA8(int index);

static __inline__ void SetFormat(AglPs2VramBuf *buf, unsigned int format)
{
    switch (format) {
    case 0:
    case 48:
        buf->bitsPerPixel = 32;
        buf->bytesPerPixel = 4;
        break;
    case 1:
    case 49:
        buf->bitsPerPixel = 24;
        buf->bytesPerPixel = 4;
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        buf->bitsPerPixel = 16;
        buf->bytesPerPixel = 2;
        break;
    }
    buf->format = format;
}

static __inline__ unsigned int CreateBuffer(AglPs2VramBuf *buf, unsigned int addr, unsigned int width,
                                            unsigned int height, unsigned int format)
{
    unsigned int size;

    SetFormat(buf, format);
    buf->width = width;
    buf->height = height;
    size = ApeAlign__H1ZUi_X01Ui_X01(
        ApeAlign__H1ZUi_X01Ui_X01(width, 64) * ApeAlign__H1ZUi_X01Ui_X01(height, 64) * buf->bytesPerPixel, 0x2000);
    buf->size = size >> 2;
    buf->base = addr >> 2;
    return size;
}

void aglPs2CreatePrimaryRenderTarget__Fv(void)
{
    unsigned int addr;
    unsigned int height = 512;

    CreatePrimary__16AglRenderSurfaceUiUiUi(gaglGlobals.width, gaglGlobals.height, 0x1D);

    addr = CreateBuffer(&gplatformGlobals.buffers[0], 0, gaglGlobals.width, 512, gplatformGlobals.colorFormat);
    addr += CreateBuffer(&gplatformGlobals.buffers[1], addr, gaglGlobals.width, height, gplatformGlobals.colorFormat);
    addr += CreateBuffer(&gplatformGlobals.buffers[2], addr, gaglGlobals.width, height, gplatformGlobals.depthFormat);
    addr += CreateBuffer(&gplatformGlobals.buffers[3], addr, gaglGlobals.width, height, 2);
    D_FE_00226900 = addr >> 2;

    gplatformGlobals.buffers[0].height = gaglGlobals.height;
    gplatformGlobals.buffers[1].height = gaglGlobals.height;
    gplatformGlobals.buffers[2].height = gaglGlobals.height;
    gplatformGlobals.buffers[3].height = gaglGlobals.height;

    func_FE_081CA8(1);
}
