/* LoadFromMem__13AglTextureMgrPCUcUiPCcT3 -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a texture from an image file held in memory; the texture is released
 * again when the image cannot be read.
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
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern AglTexture *__10AglTexture(AglTexture *self);
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z10AglTexture[];
extern const char D_FE_00128690[];

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->unk_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z10AglTexture;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglTexture), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(TextureMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00128690);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

/* Allocates a texture from the free list of its class. */
static __inline__ AglTexture *NewAglTexture(void)
{
    ApeFreeList *list = GetAllocator(_t15AglTDeferredMgr1Z10AglTexture$s_pInst.instance);
    AglTexture *self = ((AglTexture *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) self = __10AglTexture(self);
    return self;
}

extern void SetName__14AglTextureBasePCcb(AglTexture *self, const char *name, int flag);
extern int _LoadFromMem__10AglTexturePCUcUiPCcT3(AglTexture *self, const unsigned char *data, u32 size, const char *type, const char *name);

AglTexture *LoadFromMem__13AglTextureMgrPCUcUiPCcT3(const unsigned char *data, u32 size, const char *type, const char *name)
{
    AglTexture *self;

    if (data == 0) return 0;
    self = NewAglTexture();
    SetName__14AglTextureBasePCcb(self, name, 1);
    if (!_LoadFromMem__10AglTexturePCUcUiPCcT3(self, data, size, type, name)) {
        self->vtbl[2].func((char *)self + self->vtbl[2].delta);
        return 0;
    }
    return self;
}
