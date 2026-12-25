/* DrawAll__19ApeLightInstanceMgr -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every live light instance, creating the free list of the class on first
 * use.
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
    int unk_24;                             /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

typedef struct ApeLightInstance ApeLightInstance;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern const VMethod _vt$11ApeFreeList[];
extern WorldMgrRef _t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z16ApeLightInstance[];
extern const char D_FE_00133EE8[];
extern ApeLightInstance *GetFirstObject__t12ApeTFreeList1Z16ApeLightInstance(ApeFreeList *self);
extern ApeLightInstance *GetNextObject__t12ApeTFreeList1Z16ApeLightInstanceP16ApeLightInstance(ApeFreeList *self, ApeLightInstance *object);
extern void Draw__16ApeLightInstance(ApeLightInstance *self);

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
    list->vtbl = _vt$t12ApeTFreeList1Z16ApeLightInstance;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x160, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00133EE8);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

static __inline__ ApeLightInstance *FirstLight(void)
{
    return GetFirstObject__t12ApeTFreeList1Z16ApeLightInstance(GetAllocator(_t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst.instance));
}

static __inline__ ApeLightInstance *NextLight(ApeLightInstance *light)
{
    return GetNextObject__t12ApeTFreeList1Z16ApeLightInstanceP16ApeLightInstance(_t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst.instance->allocator, light);
}

void DrawAll__19ApeLightInstanceMgr(void)
{
    ApeLightInstance *light;

    for (light = FirstLight(); light != 0; light = NextLight(light))
        Draw__16ApeLightInstance(light);
}
