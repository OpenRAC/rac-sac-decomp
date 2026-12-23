/* SyncDirty__8ApeWorldb -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Synchronizes every geometry, light and emitter instance that has no parent;
 * attached instances are left to the object they hang from.
 */

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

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

typedef struct WorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

typedef struct ApeInstance {
    char pad_000[0xF0];
    struct ApeInstance *parent;             /* 0xF0 */
} ApeInstance;

extern void Sync__6ApeObjbT1(ApeInstance *self, int force, int recurse);
extern const VMethod _vt$11ApeFreeList[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->unk_24 = 0;
}

/* The object list of one instance class: created on first use, then walked. */
#define DEFINE_INSTANCE_LIST(T, SIZE, NAME)                                              \
extern WorldMgrRef _t12ApeTWorldMgr1Z##T##$s_pInst;                                      \
extern const VMethod _vt$t12ApeTFreeList1Z##T[];                                         \
extern const char NAME[];                                                                \
extern ApeInstance *GetFirstObject__t12ApeTFreeList1Z##T(ApeFreeList *self);             \
extern ApeInstance *GetNextObject__t12ApeTFreeList1Z##T##P##T(ApeFreeList *self, ApeInstance *object); \
                                                                                         \
static __inline__ void Construct_##T(ApeFreeList *list, unsigned int count, const char *name) \
{                                                                                        \
    InitFreeList(list, name);                                                            \
    list->vtbl = _vt$t12ApeTFreeList1Z##T;                                               \
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, SIZE, count, 0, 0);                  \
}                                                                                        \
                                                                                         \
static __inline__ ApeFreeList *GetList_##T(WorldMgr *mgr)                                \
{                                                                                        \
    if (mgr->list == 0) {                                                                \
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);  \
                                                                                         \
        Construct_##T(list, mgr->count, NAME);                                           \
        mgr->list = list;                                                                \
    }                                                                                    \
    return mgr->list;                                                                    \
}                                                                                        \
                                                                                         \
static __inline__ ApeInstance *First_##T(void)                                           \
{                                                                                        \
    return GetFirstObject__t12ApeTFreeList1Z##T(GetList_##T(_t12ApeTWorldMgr1Z##T##$s_pInst.instance)); \
}                                                                                        \
                                                                                         \
static __inline__ ApeInstance *Next_##T(ApeInstance *object)                             \
{                                                                                        \
    return GetNextObject__t12ApeTFreeList1Z##T##P##T(_t12ApeTWorldMgr1Z##T##$s_pInst.instance->list, object); \
}

DEFINE_INSTANCE_LIST(15ApeGeomInstance, 0x150, D_FE_00133F48)
DEFINE_INSTANCE_LIST(16ApeLightInstance, 0x160, D_FE_00133EE8)
DEFINE_INSTANCE_LIST(18ApeEmitterInstance, 0x150, D_FE_00133FA8)

void SyncDirty__8ApeWorldb(void *self, int force)
{
    ApeInstance *it;
    ApeInstance *object;
    ApeInstance *next;

    it = First_15ApeGeomInstance();
    while (it != 0) {
        object = it;
        next = Next_15ApeGeomInstance(object);
        it = next;
        if (object->parent == 0) {
            Sync__6ApeObjbT1(object, 0, 0);
        }
    }

    it = First_16ApeLightInstance();
    while (it != 0) {
        object = it;
        next = Next_16ApeLightInstance(object);
        it = next;
        if (object->parent == 0) {
            Sync__6ApeObjbT1(object, 0, 0);
        }
    }

    it = First_18ApeEmitterInstance();
    while (it != 0) {
        object = it;
        next = Next_18ApeEmitterInstance(object);
        it = next;
        if (object->parent == 0) {
            Sync__6ApeObjbT1(object, 0, 0);
        }
    }
}
