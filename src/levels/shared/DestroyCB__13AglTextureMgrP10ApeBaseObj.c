/* DestroyCB__13AglTextureMgrP10ApeBaseObj -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a texture and gives its memory back to the free list of its class.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                         /* 0x00 */
    unsigned int type : 6;                  /* 0x02 */
    unsigned int id : 22;                   /* 0x04 */
    unsigned int flags : 4;
    void *tag;                              /* 0x08 */
    const VMethod *vtbl;                    /* 0x0C */
} ApeBaseObj;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int unk_24;                             /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

/* The registry of every live texture. */
typedef struct TextureMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
} TextureMgr;

typedef struct TextureMgrRef {
    TextureMgr *instance;
} TextureMgrRef;

extern TextureMgrRef _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z10AglTexture[];
extern const char D_FE_00128690[];
extern ApeBaseObj *ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, unsigned int size, unsigned int count, void *parent, int fixed);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->unk_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, unsigned int count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z10AglTexture;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC8, count, 0, 0);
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

void DestroyCB__13AglTextureMgrP10ApeBaseObj(ApeBaseObj *object)
{
    ApeBaseObj *self = ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(object, 1);
    ApeFreeList *list;

    self->vtbl[1].func((char *)self + self->vtbl[1].delta, 2);
    list = GetAllocator(_t15AglTDeferredMgr1Z10AglTexture$s_pInst.instance);
    list->vtbl[4].func((char *)list + list->vtbl[4].delta, self);
}
