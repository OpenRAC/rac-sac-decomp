/* ContainerIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the container chunk of a set of emission properties: creates the object
 * and announces it to the resource manager before and after its sub-chunks are
 * read.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PointContainerIFFCB__19ApePointInstanceMgrRQ23IFF7CReaderPv.c.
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
    void (*func)();
} VMethod;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int field_24;                           /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

/* The registry of every loaded object of one class. */
typedef struct ResourceMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    u32 count;                              /* 0x04 */
    void (*notify)();                       /* 0x08 */
    void *notifyArg;                        /* 0x0C */
} ResourceMgr;

typedef struct ResourceMgrRef {
    ResourceMgr *instance;
} ResourceMgrRef;

typedef struct CReader CReader;
typedef struct AglEmitProperties AglEmitProperties;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern AglEmitProperties *__17AglEmitProperties(AglEmitProperties *self);
extern void Process__Q23IFF7CReaderPv(CReader *reader, void *object);
extern ResourceMgrRef _t15AglTResourceMgr1Z17AglEmitProperties$s_pInst;
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z17AglEmitProperties[];
extern const char D_FE_001295D8[];

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z17AglEmitProperties;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x70, count, 0, 0);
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

/* Allocates an object of the class from its free list. */
static __inline__ AglEmitProperties *NewEmitProperties(void)
{
    ApeFreeList *list = GetAllocator(_t15AglTResourceMgr1Z17AglEmitProperties$s_pInst.instance);
    AglEmitProperties *self = ((AglEmitProperties *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) self = __17AglEmitProperties(self);
    return self;
}

static __inline__ void Announce(ResourceMgr *mgr, void *object, int loaded)
{
    if (mgr->notify != 0) mgr->notify(object, mgr->notifyArg, loaded);
}

int ContainerIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    AglEmitProperties *self = NewEmitProperties();

    Announce(_t15AglTResourceMgr1Z17AglEmitProperties$s_pInst.instance, self, 0);
    Process__Q23IFF7CReaderPv(reader, self);
    Announce(_t15AglTResourceMgr1Z17AglEmitProperties$s_pInst.instance, self, 1);
    return 1;
}
