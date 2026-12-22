/* GeomContainerIFFCB__18ApeGeomInstanceMgrRQ23IFF7CReaderPv -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the container chunk of an instance: creates the object, announces it to
 * the registry before and after its sub-chunks are read, then attaches it to
 * its parent, if any.  One flag of a new geometry instance is
 * cleared last.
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
    int f24;                                /* 0x24 */
    int f28, f2C, f30;
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
};

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
    void (*notify)();                       /* 0x08 */
    void *notifyArg;                        /* 0x0C */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

typedef struct ApeBaseObj {
    short refCount;                         /* 0x00 */
    u32 type : 6;                           /* 0x02 */
    u32 id : 22;                            /* 0x04 */
    u32 flags : 4;
    void *tag;                              /* 0x08 */
    const VMethod *vtbl;                    /* 0x0C */
} ApeBaseObj;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern const VMethod _vt$11ApeFreeList[];

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->f24 = 0;
}

typedef struct CReader CReader;
extern WorldMgrRef _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern const char D_FE_00133F48[];

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z15ApeGeomInstance;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x150, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00133F48);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

typedef struct ApeInstance {
    ApeBaseObj base;                        /* 0x000 */
    char pad_010[0x120];
    unsigned long long flags;               /* 0x130 */
} ApeInstance;

extern ApeInstance *__11ApeInstance15ApeEBaseObjType(ApeInstance *self, int type);
extern void Process__Q23IFF7CReaderPv(CReader *reader, void *object);
extern ApeBaseObj *ApeBaseObjCastInstance__H1Z11ApeInstance_Pv_PX01(void *object);
extern const VMethod _vt$15ApeGeomInstance[];

/* Allocates an object of the class from its free list. */
static __inline__ ApeInstance *NewApeGeomInstance(void)
{
    ApeFreeList *list = GetAllocator(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance);
    ApeInstance *self = ((ApeInstance *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) {
        __11ApeInstance15ApeEBaseObjType(self, 6);
        self->base.vtbl = _vt$15ApeGeomInstance;
    }
    return self;
}

static __inline__ void Announce(WorldMgr *mgr, void *object, int loaded)
{
    if (mgr->notify != 0) mgr->notify(object, mgr->notifyArg, loaded);
}

int GeomContainerIFFCB__18ApeGeomInstanceMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    ApeInstance *self = NewApeGeomInstance();

    Announce(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance, self, 0);
    Process__Q23IFF7CReaderPv(reader, self);
    Announce(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance, self, 1);
    if (parent != 0) {
        ApeBaseObj *owner = ApeBaseObjCastInstance__H1Z11ApeInstance_Pv_PX01(parent);

        owner->vtbl[5].func((char *)owner + owner->vtbl[5].delta, self, 0);
    }
    self->flags &= ~(1ULL << 51);
    return 1;
}
