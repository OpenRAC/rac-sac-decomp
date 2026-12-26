/* LoadDxtIFFCB__10AglTextureRQ23IFF7CReaderPv -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the chunk with a compressed image of a texture: takes the image apart into 32-bit
 * pixels, turns those into 16-bit ones, and gives them to the texture. Works in the
 * temporary memory and frees it again.
 */

typedef struct VMethod {
    short delta;
    short index;
    void *(*func)();
} VMethod;

typedef struct AglTexture {
    char pad_00[0x0C];
    const VMethod *vtbl;                    /* 0x0C */
    char pad_10[0x24];
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
    char texture[4];                        /* 0x38 */
} AglTexture;

typedef struct DdsHeader {
    int unk_00[3];
    unsigned int height;                    /* 0x0C */
    unsigned int width;                     /* 0x10 */
} DdsHeader;

extern AglTexture *ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern unsigned int GetChunkSize__CQ23IFF7CReader(const void *reader);
extern unsigned int Read__Q23IFF7CReaderPvUi(void *reader, void *data, unsigned int size);
extern void *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(void *self, unsigned int size);
extern void Free__11ApeMemStackPv(void *self, void *memory);
extern int DDSDecompress(const void *image, void *pixels);
extern void Convert32to16BPP__10AglTexturePvUiUiT1(const void *pixels, unsigned int width, unsigned int height, void *converted);
extern void SetImage__10AgxTexturePvUsUsUsbPCc(void *self, void *pixels, unsigned short width, unsigned short height, unsigned short depth, int copy, const char *name);

static __inline__ const char *GetName(AglTexture *self)
{
    return self->vtbl[3].func((char *)self + self->vtbl[3].delta);
}

int LoadDxtIFFCB__10AglTextureRQ23IFF7CReaderPv(void *reader, void *parent)
{
    AglTexture *texture = ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(parent, 1);
    unsigned int chunkSize = GetChunkSize__CQ23IFF7CReader(reader);
    DdsHeader *image = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), chunkSize);
    unsigned int size;
    void *pixels;
    void *converted;

    Read__Q23IFF7CReaderPvUi(reader, image, chunkSize);
    size = image->width * image->height * 4;
    pixels = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), size);
    DDSDecompress(image, pixels);
    converted = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), size / 2);
    Convert32to16BPP__10AglTexturePvUiUiT1(pixels, image->width, image->height, converted);
    texture->width = image->width;
    texture->height = image->height;
    SetImage__10AgxTexturePvUsUsUsbPCc(&texture->texture, converted, texture->width, texture->height, 16, 1, GetName(texture));
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), converted);
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), pixels);
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), image);
    return 1;
}
