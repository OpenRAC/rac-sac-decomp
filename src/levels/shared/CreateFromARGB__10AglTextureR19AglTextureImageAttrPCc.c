/* CreateFromARGB__10AglTextureR19AglTextureImageAttrPCc -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the texture the size, the pixels and, for a paletted format, the palette of
 * an image.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *(*func)();
} VMethod;

typedef struct AgxTexture {
    char pad_00[0x77];
    unsigned char paletted;                 /* 0x77 */
} AgxTexture;

typedef struct AglTexture {
    char pad_00[0x0C];
    const VMethod *vtbl;                    /* 0x0C */
    char pad_10[0x24];
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
    AgxTexture texture;                     /* 0x38 */
} AglTexture;

/* The pixels and the palette of an image read from a file. */
typedef struct AglTextureImageAttr {
    void *pixels;                           /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
    unsigned short depth;                   /* 0x08 */
    void *palette;                          /* 0x0C */
    unsigned short paletteSize;             /* 0x10 */
    unsigned short unk_12;                  /* 0x12 */
} AglTextureImageAttr;

extern void SetImage__10AgxTexturePvUsUsUsbPCc(AgxTexture *self, void *pixels, unsigned short width, unsigned short height, unsigned short depth, int copy, const char *name);
extern void SetPalette__10AgxTexturePvUsUsbPCc(AgxTexture *self, void *palette, unsigned short count, unsigned short depth, int copy, const char *name);

static __inline__ const char *GetName(AglTexture *self)
{
    return self->vtbl[3].func((char *)self + self->vtbl[3].delta);
}

int CreateFromARGB__10AglTextureR19AglTextureImageAttrPCc(AglTexture *self, AglTextureImageAttr *attr, const char *name)
{
    self->width = attr->width;
    self->height = attr->height;
    SetImage__10AgxTexturePvUsUsUsbPCc(&self->texture, attr->pixels, attr->width, attr->height, attr->depth, 1, GetName(self));
    if (attr->palette != 0 && self->texture.paletted == 1) {
        SetPalette__10AgxTexturePvUsUsbPCc(&self->texture, attr->palette, attr->paletteSize, attr->depth, 1, GetName(self));
    }
    return 0;
}
