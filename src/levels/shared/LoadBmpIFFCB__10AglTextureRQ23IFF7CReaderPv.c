/* LoadBmpIFFCB__10AglTextureRQ23IFF7CReaderPv -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF chunk callback for a BMP image: reads the file into temporary memory and
 * creates the texture from it.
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

typedef struct CReader CReader;
typedef struct ApeMemStack ApeMemStack;

extern AglTexture *ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern unsigned int GetChunkSize__CQ23IFF7CReader(const CReader *self);
extern unsigned int Read__Q23IFF7CReaderPvUi(CReader *self, void *data, unsigned int size);
extern ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(ApeMemStack *self, unsigned int size);
extern void Free__11ApeMemStackPv(ApeMemStack *self, void *block);
extern int ParseBMP__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc(const unsigned char *data, unsigned int size, AglTextureImageAttr *attr, const char *name);
extern int CreateFromARGB__10AglTextureR19AglTextureImageAttrPCc(AglTexture *self, AglTextureImageAttr *attr, const char *name);
extern void Free__19AglTextureImageAttr(AglTextureImageAttr *attr);

static __inline__ const char *GetName(AglTexture *self)
{
    return self->vtbl[3].func((char *)self + self->vtbl[3].delta);
}

static __inline__ void *TempAlloc(unsigned int size)
{
    return Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), size);
}

static __inline__ void TempFree(void *block)
{
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), block);
}

static __inline__ void InitImageAttr(AglTextureImageAttr *attr, int unk_12)
{
    attr->pixels = 0;
    attr->width = 0;
    attr->height = 0;
    attr->depth = 0;
    attr->palette = 0;
    attr->paletteSize = 0;
    attr->unk_12 = unk_12;
}

static __inline__ void FreeImage(AglTextureImageAttr *attr)
{
    if (attr->pixels != 0) {
        Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), attr->pixels);
        attr->pixels = 0;
    }
    if (attr->palette != 0) {
        Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), attr->palette);
        attr->palette = 0;
    }
}

int LoadBmpIFFCB__10AglTextureRQ23IFF7CReaderPv(CReader *reader, void *object)
{
    AglTexture *self = ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(object, 1);
    unsigned int size = GetChunkSize__CQ23IFF7CReader(reader);
    unsigned char *data = TempAlloc(size);
    AglTextureImageAttr attr;
    unsigned int read;
    int result;

    read = Read__Q23IFF7CReaderPvUi(reader, data, size);
    InitImageAttr(&attr, 1);
    result = ParseBMP__14AglTextureBasePCUcUiR19AglTextureImageAttrPCc(data, read, &attr, GetName(self));
    if (result == 1) {
        CreateFromARGB__10AglTextureR19AglTextureImageAttrPCc(self, &attr, GetName(self));
    }
    FreeImage(&attr);
    TempFree(data);
    Free__19AglTextureImageAttr(&attr);
    return result;
}
