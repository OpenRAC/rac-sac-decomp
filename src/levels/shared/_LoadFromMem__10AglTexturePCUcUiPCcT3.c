/* _LoadFromMem__10AglTexturePCUcUiPCcT3 -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the texture from a BMP or TGA file in memory; the extension tells which.
 */

typedef struct AglTexture AglTexture;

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

extern const char D_FE_0012BAD8[];        /* "BMP" */
extern const char D_FE_0012BAE0[];        /* "TGA" */
extern const char D_FE_0012BAE8[];        /* "AglTexture: Unknown extension:%s - %s\n" */
extern int Stricmp__9ApeStringPCcT1(const char *a, const char *b);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern int ParseBMP__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc(const unsigned char *data, unsigned int size, AglTextureImageAttr *attr, const char *name);
extern int ParseTGA__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc(const unsigned char *data, unsigned int size, AglTextureImageAttr *attr, const char *name);
extern int CreateFromARGB__10AglTextureR19AglTextureImageAttrPCc(AglTexture *self, AglTextureImageAttr *attr, const char *name);
extern void Free__19AglTextureImageAttr(AglTextureImageAttr *attr);

static __inline__ void InitImageAttr(AglTextureImageAttr *attr)
{
    attr->pixels = 0;
    attr->width = 0;
    attr->height = 0;
    attr->depth = 0;
    attr->palette = 0;
    attr->paletteSize = 0;
    attr->unk_12 = 0;
}

int _LoadFromMem__10AglTexturePCUcUiPCcT3(AglTexture *self, const unsigned char *data, unsigned int size, const char *extension, const char *name)
{
    AglTextureImageAttr attr;
    int result;

    InitImageAttr(&attr);
    if (Stricmp__9ApeStringPCcT1(extension, D_FE_0012BAD8) == 0) {
        result = ParseBMP__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc(data, size, &attr, name);
    } else {
        if (Stricmp__9ApeStringPCcT1(extension, D_FE_0012BAE0) != 0) {
            Printf__6ApeLogPCce(D_FE_0012BAE8, name, extension);
            Free__19AglTextureImageAttr(&attr);
            return 0;
        }
        result = ParseTGA__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc(data, size, &attr, name);
    }
    if (result == 1) {
        CreateFromARGB__10AglTextureR19AglTextureImageAttrPCc(self, &attr, name);
    }
    Free__19AglTextureImageAttr(&attr);
    return result;
}
