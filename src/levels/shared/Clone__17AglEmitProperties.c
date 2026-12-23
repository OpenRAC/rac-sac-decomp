/* Clone__17AglEmitProperties -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a new copy of the settings, taken from the free list of the class.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Release__18ApeEmitterInstance.c.
 */

typedef unsigned int u32;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *(*func)();
} VMethod;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int unk_24;                             /* 0x24 */
    int unk_28, unk_2C, unk_30;
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

typedef struct AglEmitProperties {
    short refCount;                         /* 0x00 */
    char unk_02[0x6E];
} AglEmitProperties;

/* The registry of every live object of one class. */
typedef struct ResourceMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
} ResourceMgr;

typedef struct ResourceMgrRef {
    ResourceMgr *instance;
} ResourceMgrRef;

extern ResourceMgrRef _t15AglTResourceMgr1Z17AglEmitProperties$s_pInst;
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z17AglEmitProperties[];
extern const char D_FE_001295D8[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern AglEmitProperties *__17AglEmitProperties(AglEmitProperties *self);
extern void Copy__17AglEmitPropertiesRC17AglEmitProperties(AglEmitProperties *self, const AglEmitProperties *other);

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
    list->vtbl = _vt$t12ApeTFreeList1Z17AglEmitProperties;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglEmitProperties), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(ResourceMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_001295D8);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

static __inline__ AglEmitProperties *Construct(void *mem)
{
    AglEmitProperties *self = mem;

    if (self != 0) {
        self = __17AglEmitProperties(self);
    }
    return self;
}

AglEmitProperties *Clone__17AglEmitProperties(const AglEmitProperties *self)
{
    ApeFreeList *list = GetAllocator(_t15AglTResourceMgr1Z17AglEmitProperties$s_pInst.instance);
    AglEmitProperties *copy = Construct(list->vtbl[3].func((char *)list + list->vtbl[3].delta));

    Copy__17AglEmitPropertiesRC17AglEmitProperties(copy, self);
    return copy;
}
