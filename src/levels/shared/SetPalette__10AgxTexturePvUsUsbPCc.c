/* SetPalette__10AgxTexturePvUsUsbPCc -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the texture its palette, copied and swizzled when asked, and fills
 * the palette's upload record and register fields.
 */

typedef struct AgxTextureEntry {
    void *data;                     /* 0x00 */
    unsigned short size;            /* 0x04 */
    unsigned short blocks;          /* 0x06 */
    unsigned short width;           /* 0x08 */
    unsigned short height;          /* 0x0A */
    unsigned int pitch : 16;        /* 0x0C */
    unsigned int field_0E : 8;      /* 0x0E */
    unsigned int format : 7;        /* 0x0F */
    unsigned int shared : 1;
} AgxTextureEntry;

/* The texture register of the graphics chip. */
typedef struct Tex0 {
    unsigned long long tbp0 : 14;
    unsigned long long tbw : 6;
    unsigned long long psm : 6;
    unsigned long long tw : 4;
    unsigned long long th : 4;
    unsigned long long tcc : 1;
    unsigned long long tfx : 2;
    unsigned long long cbp : 14;
    unsigned long long cpsm : 4;
    unsigned long long csm : 1;
    unsigned long long csa : 5;
    unsigned long long cld : 3;
} Tex0;

typedef struct AgxTexture {
    unsigned long long field_00;    /* 0x00 */
    Tex0 tex0;                      /* 0x08 */
    unsigned long long field_10;    /* 0x10 */
    unsigned long long field_18;    /* 0x18 */
    AgxTextureEntry entries[5];     /* 0x20 */
    unsigned short field_70;        /* 0x70 */
    unsigned short field_72;        /* 0x72 */
    unsigned char field_74;         /* 0x74 */
    unsigned char field_75;         /* 0x75 */
    unsigned char paletteFormat;    /* 0x76 */
    unsigned char field_77;         /* 0x77 */
} AgxTexture;

extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(unsigned int alignment, unsigned int bytes, int pool, int useReserve);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void AgxTexture_SwizzlePalette__FPUcUiUiUi(unsigned char *palette, unsigned int colors, unsigned int bits, unsigned int format);
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);

static __inline__ void SetSize(AgxTextureEntry *entry, unsigned int colors, unsigned int texelBytes)
{
    unsigned int size = ApeAlign__H1ZUi_X01Ui_X01(colors * texelBytes, 16);
    unsigned int pageSize = ApeAlign__H1ZUi_X01Ui_X01(size, 256);

    entry->size = size / 16;
    entry->blocks = (pageSize / 4 + 3) / 4;
}

void SetPalette__10AgxTexturePvUsUsbPCc(AgxTexture *self, void *palette, unsigned short colors, unsigned short bits, int copy, const char *name)
{
    AgxTextureEntry *entry = &self->entries[4];

    if (copy) {
        void *data = apePs2MemMalloc__FUiUi10ApeMemPoolb(64, colors * 4, 0, 0);

        memcpy(data, palette, colors * 4);
        palette = data;
        AgxTexture_SwizzlePalette__FPUcUiUiUi(palette, colors, bits, 0);
    } else {
        entry->shared = 1;
    }
    self->paletteFormat = 0;
    entry->data = palette;
    SetSize(entry, colors, 4);
    entry->format = self->paletteFormat;
    if (bits == 4) {
        entry->width = 1;
        entry->height = 8;
        entry->pitch = 2;
    } else {
        entry->width = 1;
        entry->height = 16;
        entry->pitch = 16;
    }
    self->tex0.cpsm = self->paletteFormat;
    self->tex0.csm = 0;
    self->tex0.csa = 0;
    self->tex0.cld = 1;
}
