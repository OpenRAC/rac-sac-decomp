/* Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType -- 1900 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds a loaded definition by the hash of its name.  The type of the
 * definition, or of its instances, selects the registry to search; any other
 * type searches the geometry, light and emitter registries in turn.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GeomContainerIFFCB__18ApeGeomInstanceMgrRQ23IFF7CReaderPv.c.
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
    int f24;                                /* 0x24 */
    int f28, f2C, f30;
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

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

typedef struct ApeHashStr {
    u32 hash;                               /* 0x00 */
} ApeHashStr;

typedef struct ApeIDefBase {
    char pad_00[0x60];
    ApeHashStr name;                        /* 0x60 */
} ApeIDefBase;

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

/* The registry templates for one class: its free list, created on first use,
 * and the search by name.  CLASS carries its length, as in the symbols. */
#define WORLD_MGR(CLASS, SIZE, NAME)                                                                          \
extern WorldMgrRef _t12ApeTWorldMgr1Z##CLASS##$s_pInst;                                                       \
extern const VMethod _vt$t12ApeTFreeList1Z##CLASS[];                                                          \
extern const char NAME[];                                                                                     \
extern ApeIDefBase *GetFirstObject__t12ApeTFreeList1Z##CLASS(ApeFreeList *list);                              \
extern ApeIDefBase *GetNextObject__t12ApeTFreeList1Z##CLASS##P##CLASS(ApeFreeList *list, ApeIDefBase *object);\
                                                                                                              \
static __inline__ void Construct_##CLASS(ApeFreeList *list, u32 count, const char *name)                      \
{                                                                                                             \
    InitFreeList(list, name);                                                                                 \
    list->vtbl = _vt$t12ApeTFreeList1Z##CLASS;                                                                \
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, SIZE, count, 0, 0);                                       \
}                                                                                                             \
                                                                                                              \
static __inline__ WorldMgr *GetMgr_##CLASS(void)                                                              \
{                                                                                                             \
    WorldMgr *mgr = _t12ApeTWorldMgr1Z##CLASS##$s_pInst.instance;                                             \
                                                                                                              \
    if (mgr->allocator == 0) {                                                                                \
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);                       \
                                                                                                              \
        Construct_##CLASS(list, mgr->count, NAME);                                                            \
        mgr->allocator = list;                                                                                \
    }                                                                                                         \
    return mgr;                                                                                               \
}                                                                                                             \
                                                                                                              \
static __inline__ ApeIDefBase *Find_##CLASS(const ApeHashStr *name)                                           \
{                                                                                                             \
    WorldMgr *mgr = GetMgr_##CLASS();                                                                         \
    ApeIDefBase *object;                                                                                      \
                                                                                                              \
    for (object = GetFirstObject__t12ApeTFreeList1Z##CLASS(mgr->allocator); object != 0;                      \
         object = GetNextObject__t12ApeTFreeList1Z##CLASS##P##CLASS(mgr->allocator, object)) {                \
        u32 hash = name->hash;                                                                                \
                                                                                                              \
        if (object->name.hash == hash) return object;                                                         \
    }                                                                                                         \
    return 0;                                                                                                 \
}

WORLD_MGR(10ApeGeomDef, 0xA0, D_FE_00134048)
WORLD_MGR(11ApeLightDef, 0xA0, D_FE_001340C0)
WORLD_MGR(13ApeEmitterDef, 0x80, D_FE_00134140)
WORLD_MGR(15ApeCollisionDef, 0xC0, D_FE_00134200)
WORLD_MGR(11ApePointDef, 0x70, D_FE_00134260)

ApeIDefBase *Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType(const ApeHashStr *name, int type)
{
    ApeIDefBase *object;

    switch (type) {
    case 6:
    case 17:
        return Find_10ApeGeomDef(name);
    case 7:
    case 18:
        return Find_11ApeLightDef(name);
    case 8:
    case 19:
        return Find_13ApeEmitterDef(name);
    /* These two types search the emitter registry too, in a case of their own. */
    case 9:
    case 20:
        return Find_13ApeEmitterDef(name);
    case 11:
    case 22:
        return Find_15ApeCollisionDef(name);
    case 10:
    case 21:
        return Find_11ApePointDef(name);
    default:
        object = Find_10ApeGeomDef(name);
        if (object != 0) return object;
        object = Find_11ApeLightDef(name);
        if (object != 0) return object;
        return Find_13ApeEmitterDef(name);
    }
}
