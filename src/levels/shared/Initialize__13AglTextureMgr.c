/* Initialize__13AglTextureMgr -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the texture registry, sized by the configuration or by a default,
 * registers the readers of its chunks and loads the default white texture.
 */

typedef unsigned int u32;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList ApeFreeList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int unk_24;                             /* 0x24 */
    int unk_28, unk_2C, unk_30;
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
};

/* The registry of every live texture. */
typedef struct TextureMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
    void (*notify)();                       /* 0x08 */
    void *notifyArg;                        /* 0x0C */
} TextureMgr;

typedef struct TextureMgrRef {
    TextureMgr *instance;
} TextureMgrRef;

typedef struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0x0A];
    const VMethod *vtbl;                    /* 0x0C */
    char pad_10[0x24];
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
    char texture[0x78];                     /* 0x38 */
    void *surface;                          /* 0xB0 */
    char pad_B4[0x14];
} AglTexture;                               /* 0xC8 */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern TextureMgrRef _t15AglTDeferredMgr1Z10AglTexture$s_pInst;

typedef struct CReader CReader;
typedef int (*ChunkReader)(CReader *reader, void *parent);

/* The configured number of textures; zero selects the default. */
extern short D_FE_002253BA;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(u32 tag, ChunkReader read, const char *name, const char *alias, int replace);
extern int ContainerIFFCB__13AglTextureMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadHdrIFFCB__13AglTextureMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int UnhandledIFFCB__13AglTextureMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern void _Initialize__13AglTextureMgr(void);
extern AglTexture *LoadFromMem__13AglTextureMgrPCUcUiPCcT3(const unsigned char *data, u32 size, const char *type, const char *name);
extern void SetName__14AglTextureBasePCcb(AglTexture *self, const char *name, int flag);
extern u32 aglTextureWhiteBmp_size;
extern const unsigned char aglTextureWhiteBmp_data[];
extern AglTexture *_13AglTextureMgr$s_pDefault[2];
extern const char D_FE_001287B8[];          /* "Bmp" */
extern const char D_FE_001287C0[];          /* "MEM:White.Bmp" */
extern const char D_FE_001287D0[];          /* "APE_WHITE" */

static __inline__ int Capacity(short count, int fallback)
{
    if (count != 0) return count > 0 ? count : 0;
    return fallback;
}

static __inline__ void CreateTextureMgr(TextureMgrRef *ref, int count)
{
    TextureMgr *mgr = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(TextureMgr), 0, 16);

    mgr->count = count;
    mgr->allocator = 0;
    mgr->notify = 0;
    ref->instance = mgr;
}

void Initialize__13AglTextureMgr(void)
{
    AglTexture *white;

    CreateTextureMgr(&_t15AglTDeferredMgr1Z10AglTexture$s_pInst, Capacity(D_FE_002253BA, 0x400));
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x52584554, ContainerIFFCB__13AglTextureMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x48525854, LoadHdrIFFCB__13AglTextureMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4E545844, UnhandledIFFCB__13AglTextureMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x53444454, UnhandledIFFCB__13AglTextureMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x41475454, UnhandledIFFCB__13AglTextureMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x504D4254, UnhandledIFFCB__13AglTextureMgrRQ23IFF7CReaderPv, 0, 0, 1);
    _Initialize__13AglTextureMgr();
    white = LoadFromMem__13AglTextureMgrPCUcUiPCcT3(aglTextureWhiteBmp_data, aglTextureWhiteBmp_size, D_FE_001287B8, D_FE_001287C0);
    if (white != 0) {
        SetName__14AglTextureBasePCcb(white, D_FE_001287D0, 1);
        _13AglTextureMgr$s_pDefault[0] = white;
        _13AglTextureMgr$s_pDefault[1] = white;
    }
}
