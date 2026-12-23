/* Destroy__14AglTopologyMgrP10ApeBaseObj -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a topology object and gives its memory back to the free list of
 * its class.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Release__15ApeCollisionDef.c.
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

/* The registry of the topologies. */
typedef struct DeferredMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
} DeferredMgr;

typedef struct DeferredMgrRef {
    DeferredMgr *instance;
} DeferredMgrRef;

typedef struct ApeBaseObj {
    short refCount;                         /* 0x00 */
    u32 flags;                              /* 0x04 */
    void *tag;                              /* 0x08 */
    const VMethod *vtbl;                    /* 0x0C */
} ApeBaseObj;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z11AglTopology[];
extern DeferredMgrRef _t15AglTDeferredMgr1Z11AglTopology$s_pInst;
extern const char D_FE_00129180[];

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->f24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z11AglTopology;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x140, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(DeferredMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00129180);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

extern ApeBaseObj *ApeBaseObjCast__H1Z11AglTopology_Pv15ApeEBaseObjType_PX01(void *object, int type);

void Destroy__14AglTopologyMgrP10ApeBaseObj(ApeBaseObj *object)
{
    ApeBaseObj *self = ApeBaseObjCast__H1Z11AglTopology_Pv15ApeEBaseObjType_PX01(object, 3);
    ApeFreeList *list;

    self->vtbl[1].func((char *)self + self->vtbl[1].delta, 2);
    list = GetAllocator(_t15AglTDeferredMgr1Z11AglTopology$s_pInst.instance);
    list->vtbl[4].func((char *)list + list->vtbl[4].delta, self);
}
