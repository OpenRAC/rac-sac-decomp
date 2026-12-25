/* Create__21ApeEmitterInstanceMgrP13ApeEmitterDef -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an emitter instance from the free list of its class and binds it to the
 * given definition.
 * The pointer that the base constructor returns is not used.
 * Adapted from rac-sac-decomp src/levels/shared/EmitterContainerIFFCB__21ApeEmitterInstanceMgrRQ23IFF7CReaderPv.c.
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
    void *allocator;                        /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    u32 count;                              /* 0x04 */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z18ApeEmitterInstance[];
extern WorldMgrRef _t12ApeTWorldMgr1Z18ApeEmitterInstance$s_pInst;
extern const char D_FE_00133FA8[];

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->allocator = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z18ApeEmitterInstance;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x150, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetFreeList(WorldMgr *mgr)
{
    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00133FA8);
        mgr->list = list;
    }
    return mgr->list;
}

typedef struct ApeInstance {
    char pad_00[0xC];
    const VMethod *vtbl;                    /* 0x0C */
} ApeInstance;

extern ApeInstance *__11ApeInstance15ApeEBaseObjType(ApeInstance *self, int type);
extern void _Create__11ApeInstanceP11ApeIDefBase(ApeInstance *self, void *def);
extern const VMethod _vt$18ApeEmitterInstance[];

/* Allocates an instance from the free list of the class. */
static __inline__ ApeInstance *NewApeEmitterInstance(void)
{
    ApeFreeList *list = GetFreeList(_t12ApeTWorldMgr1Z18ApeEmitterInstance$s_pInst.instance);
    ApeInstance *self = ((ApeInstance *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) {
        __11ApeInstance15ApeEBaseObjType(self, 8);
        self->vtbl = _vt$18ApeEmitterInstance;
    }
    return self;
}

ApeInstance *Create__21ApeEmitterInstanceMgrP13ApeEmitterDef(void *def)
{
    ApeInstance *self = NewApeEmitterInstance();

    _Create__11ApeInstanceP11ApeIDefBase(self, def);
    return self;
}
