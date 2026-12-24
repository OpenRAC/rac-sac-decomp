/* SetImage__10AgxTexturePvUsUsUsbPCc -- 1220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds one mip level to a texture: copies its pixels if asked, works out its
 * size in video memory, halves it until it fits, and fills in the texture
 * registers of the graphics synthesizer. The 32-bit case sets the format to 0
 * again, although that is already its default.
 */

typedef struct AgxTextureEntry {
    void *pixels;                /* 0x00 */
    unsigned short transferSize; /* 0x04, in 16-byte units */
    unsigned short vramQuads;    /* 0x06, in 16-byte units */
    unsigned short bufferWidth;  /* 0x08, in 64-pixel units */
    unsigned short width;        /* 0x0A */
    unsigned int height : 16;    /* 0x0C */
    unsigned int widthUnits : 8; /* 0x0E */
    unsigned int format : 7;     /* 0x0F */
    unsigned int borrowed : 1;   /* 0x0F */
} AgxTextureEntry;

typedef struct AgxTex0 {
    unsigned long long tbp0 : 14;
    unsigned long long tbw : 6;
    unsigned long long psm : 6;
    unsigned long long tw : 4;
    unsigned long long th : 4;
    unsigned long long tcc : 1;
    unsigned long long tfx : 2;
    unsigned long long rest : 27;
} AgxTex0;

typedef struct AgxTex1 {
    unsigned long long lcm : 1;
    unsigned long long pad1 : 1;
    unsigned long long mxl : 3;
    unsigned long long rest : 59;
} AgxTex1;

typedef struct AgxMipTbp1 {
    unsigned long long tbp1 : 14;
    unsigned long long tbw1 : 6;
    unsigned long long tbp2 : 14;
    unsigned long long tbw2 : 6;
    unsigned long long tbp3 : 14;
    unsigned long long tbw3 : 6;
    unsigned long long pad60 : 4;
} AgxMipTbp1;

typedef struct AgxTexture {
    unsigned long long q00;      /* 0x00 */
    AgxTex0 tex0;                /* 0x08 */
    AgxTex1 tex1;                /* 0x10 */
    AgxMipTbp1 mipTbp1;          /* 0x18 */
    AgxTextureEntry entries[5];  /* 0x20 */
    unsigned short width;        /* 0x70 */
    unsigned short height;       /* 0x72 */
    unsigned char bitsPerPixel;  /* 0x74 */
    unsigned char format;        /* 0x75 */
    unsigned char b76;           /* 0x76 */
    unsigned char numLevels;     /* 0x77 */
} AgxTexture;

typedef struct VramUsage {
    unsigned int words;          /* 0x00, in 32-bit words */
} VramUsage;

extern VramUsage D_FE_00226900;

extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(unsigned int alignment, unsigned int bytes, int pool,
                                                 int useReserve);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, unsigned int offset);
extern void SyncDCache(void *start, void *end);
extern void aglPs2VramGetPixelAllocSize__FUiPUiT1(unsigned int format, unsigned int *width,
                                                  unsigned int *height);
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Warn__6ApeLogPCce(const char *format, ...);

/* Rounds the position of a last element up to the end of its block. */
static __inline__ unsigned int BlockEnd(unsigned int last, unsigned int block)
{
    return (last + block) & -block;
}

/* Number of the highest bit set. */
static __inline__ int Log2(unsigned int value)
{
    int bit = 31;
    unsigned int mask = 0x80000000;

    while (!(value & mask) && bit > 0) {
        mask >>= 1;
        bit--;
    }
    return bit;
}

void SetImage__10AgxTexturePvUsUsUsbPCc(AgxTexture *self, void *pixels, unsigned short width,
                                        unsigned short height, unsigned short bitsPerPixel,
                                        int copy, const char *name)
{
    AgxTextureEntry *entry = &self->entries[self->numLevels];
    unsigned int format;
    unsigned int pixelsPerWord;
    unsigned int alignedWidth;
    unsigned int alignedHeight;
    unsigned int allocWidth;
    unsigned int allocHeight;
    unsigned int vramWords;
    unsigned int vramQuads;
    unsigned int transferSize;
    unsigned int available;
    unsigned int bufferWidth;

    if (copy) {
        int size = width * height * bitsPerPixel / 8;
        void *buffer = apePs2MemMalloc__FUiUi10ApeMemPoolb(0x40, size, 0, 0);

        memcpy(buffer, pixels, size);
        SyncDCache(buffer, ApePtrAdd__H1Zv_PX01Ui_PX01(buffer, size));
        pixels = buffer;
    } else {
        entry->borrowed = 1;
    }

    pixelsPerWord = 0;
    format = 0;
    switch (bitsPerPixel) {
    case 4:
        format = 0x14;
        pixelsPerWord = 8;
        break;
    case 8:
        format = 0x13;
        pixelsPerWord = 4;
        break;
    case 16:
        format = 2;
        pixelsPerWord = 2;
        break;
    case 24:
        format = 1;
        pixelsPerWord = 1;
        break;
    case 32:
        format = 0;
        pixelsPerWord = 1;
        break;
    }

    alignedWidth = BlockEnd(width - 1, pixelsPerWord);
    alignedHeight = (height + 7) & ~7;
    if (self->numLevels == 0) {
        self->format = format;
        self->bitsPerPixel = bitsPerPixel;
        self->width = alignedWidth;
        self->height = alignedHeight;
    }
    entry->pixels = pixels;
    entry->width = alignedWidth;
    entry->height = alignedHeight;

    allocWidth = alignedWidth;
    allocHeight = alignedHeight;
    aglPs2VramGetPixelAllocSize__FUiPUiT1(self->format, &allocWidth, &allocHeight);

    vramWords = allocWidth / pixelsPerWord * allocHeight;
    bufferWidth = allocWidth >> 6;
    if (bufferWidth == 0)
        bufferWidth = 1;
    entry->bufferWidth = bufferWidth;
    vramWords = (vramWords + 63) & ~63U;
    vramQuads = vramWords >> 2;
    entry->vramQuads = vramQuads;
    transferSize =
        ApeAlign__H1ZUi_X01Ui_X01(alignedWidth / pixelsPerWord * alignedHeight * 4, 16) >> 4;
    entry->transferSize = transferSize;

    available = 0xFFF00 - D_FE_00226900.words;
    if (vramQuads * 4 > available)
        Warn__6ApeLogPCce(Make__9ApeStringPCce("Texture too big for VRAM - %s", name));
    while (vramQuads * 4 > available || transferSize > 0x7FFF) {
        vramQuads >>= 1;
        transferSize >>= 2;
        alignedHeight >>= 1;
        entry->height >>= 1;
        self->height >>= 1;
        entry->vramQuads = vramQuads;
        entry->transferSize = transferSize;
    }

    if (self->numLevels == 0) {
        self->tex0.tbw = entry->bufferWidth;
        self->tex0.psm = self->format;
        self->tex0.tw = Log2(alignedWidth);
        self->tex0.th = Log2(alignedHeight);
        self->tex0.tcc = 1;
        self->tex0.tfx = 0;
    } else {
        self->tex1.mxl = self->numLevels;
        switch (self->numLevels) {
        case 1:
            self->mipTbp1.tbw1 = entry->bufferWidth;
            break;
        case 2:
            self->mipTbp1.tbw2 = entry->bufferWidth;
            break;
        case 3:
            self->mipTbp1.tbw3 = entry->bufferWidth;
            break;
        }
    }
    entry->format = self->format;
    entry->widthUnits = entry->bufferWidth;
    self->numLevels++;
}
