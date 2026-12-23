/* Create__19ApePointInstanceMgrP11ApeIDefBase -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a point instance from the free list of its class, gives it its definition
 * and names it after that.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PointContainerIFFCB__19ApePointInstanceMgrRQ23IFF7CReaderPv.c.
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

extern WorldMgrRef _t12ApeTWorldMgr1Z16ApePointInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z16ApePointInstance[];
extern const char D_FE_00135010[];

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z16ApePointInstance;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x110, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00135010);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

typedef struct ApeInstance {
    ApeBaseObj base;                        /* 0x000 */
} ApeInstance;

extern ApeInstance *__6ApeObj15ApeEBaseObjType(ApeInstance *self, int type);
extern void SetName__6ApeObjPCcb(ApeInstance *self, const char *name, int flag);
extern const VMethod _vt$16ApePointInstance[];

/* Allocates an object of the class from its free list. */
static __inline__ ApeInstance *NewApePointInstance(void)
{
    ApeFreeList *list = GetAllocator(_t12ApeTWorldMgr1Z16ApePointInstance$s_pInst.instance);
    ApeInstance *self = ((ApeInstance *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) {
        __6ApeObj15ApeEBaseObjType(self, 10);
        self->base.vtbl = _vt$16ApePointInstance;
    }
    return self;
}

ApeInstance *Create__19ApePointInstanceMgrP11ApeIDefBase(ApeBaseObj *def)
{
    ApeInstance *self = NewApePointInstance();

    self->base.vtbl[9].func((char *)self + self->base.vtbl[9].delta, def);
    SetName__6ApeObjPCcb(self, ((const char *(*)(void *))def->vtbl[3].func)((char *)def + def->vtbl[3].delta), 1);
    return self;
}
