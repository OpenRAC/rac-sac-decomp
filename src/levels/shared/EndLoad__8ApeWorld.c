/* EndLoad__8ApeWorld -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the loading of a world: clears the loading state and, when the world
 * asks for it, synchronises every light, geometry and emitter instance and
 * looks up its visibility set and lights.
 */

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)();                 /* 0x04 */
} VMethod;

typedef struct ApeFreeList {
    ApeLList lists[3];              /* 0x00 */
    void *field24;                  /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const void *vtable;             /* 0x38 */
} ApeFreeList;

typedef struct ApeTWorldMgr {
    ApeFreeList *list;              /* 0x00 */
    unsigned int count;             /* 0x04 */
} ApeTWorldMgr;

typedef struct WorldMgrRef {
    ApeTWorldMgr *ptr;
} WorldMgrRef;

struct ApeAllocator;

typedef struct ApeWorld {
    char pad_00[0x5C];
    int flags;                      /* 0x5C */
} ApeWorld;

typedef struct ApeInstance {
    char pad_00[0xF0];
    int field_F0;                   /* 0xF0 */
} ApeInstance;

typedef struct ApeCookedBuffers ApeCookedBuffers;

extern void SetIsLoading__6ApeObjb(int isLoading);
extern void SetLoadingCookedBuffers__16ApeCookedBuffersP16ApeCookedBuffers(ApeCookedBuffers *buffers);
extern void SyncDirty__8ApeWorldb(void *self, int flag);
extern void PostLoadCallback__18ApeGeomInstanceMgr(void);
extern void Sync__6ApeObjbT1(void *self, int arg1, int arg2);
extern void FindPVS__11ApeInstanceb(ApeInstance *self, int arg);
extern void FindLightSet__11ApeInstanceb(ApeInstance *self, int arg);
extern void Register__14ApeLightSetMgrP16ApeLightInstance(ApeInstance *light);
extern void FindFixedGlobals__19ApeLightInstanceMgr(void);

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(
    ApeFreeList *self, unsigned int elementSize, unsigned int count,
    struct ApeAllocator *allocator, int clear);
extern const VMethod _vt$11ApeFreeList[];

extern WorldMgrRef _t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z16ApeLightInstance[];
extern const char D_FE_00133EE8[];
extern ApeInstance *GetFirstObject__t12ApeTFreeList1Z16ApeLightInstance(ApeFreeList *self);
extern ApeInstance *GetNextObject__t12ApeTFreeList1Z16ApeLightInstanceP16ApeLightInstance(
    ApeFreeList *self, ApeInstance *object);

extern WorldMgrRef _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern const char D_FE_00133F48[];
extern ApeInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *self);
extern ApeInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(
    ApeFreeList *self, ApeInstance *object);

extern WorldMgrRef _t12ApeTWorldMgr1Z18ApeEmitterInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z18ApeEmitterInstance[];
extern const char D_FE_00133FA8[];
extern ApeInstance *GetFirstObject__t12ApeTFreeList1Z18ApeEmitterInstance(ApeFreeList *self);
extern ApeInstance *GetNextObject__t12ApeTFreeList1Z18ApeEmitterInstanceP18ApeEmitterInstance(
    ApeFreeList *self, ApeInstance *object);

/* The world manager template: its free list is made on first use. */
#define WORLD_MGR(Class, Object, mangled, elementSize, listName)                              \
    static __inline__ Object *First##Class(void)                                              \
    {                                                                                         \
        ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z##mangled##$s_pInst.ptr;                        \
                                                                                              \
        if (mgr->list == 0) {                                                                 \
            ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);         \
            unsigned int count = mgr->count;                                                  \
            const char *name = listName;                                                      \
                                                                                              \
            list->vtable = _vt$11ApeFreeList;                                                 \
            Reset__8ApeLList(&list->lists[0]);                                                \
            Reset__8ApeLList(&list->lists[1]);                                                \
            Reset__8ApeLList(&list->lists[2]);                                                \
            list->name = name;                                                                \
            list->field24 = 0;                                                                \
            list->vtable = _vt$t12ApeTFreeList1Z##mangled;                                    \
            Create__11ApeFreeListUiUiP12ApeAllocatorb(list, elementSize, count, 0, 0);        \
            mgr->list = list;                                                                 \
        }                                                                                     \
        return GetFirstObject__t12ApeTFreeList1Z##mangled(mgr->list);                         \
    }                                                                                         \
                                                                                              \
    static __inline__ Object *Next##Class(Object *object)                                     \
    {                                                                                         \
        return GetNextObject__t12ApeTFreeList1Z##mangled##P##mangled(                         \
            _t12ApeTWorldMgr1Z##mangled##$s_pInst.ptr->list, object);                         \
    }

WORLD_MGR(LightInstance, ApeInstance, 16ApeLightInstance, 0x160, D_FE_00133EE8)
WORLD_MGR(GeomInstance, ApeInstance, 15ApeGeomInstance, 0x150, D_FE_00133F48)
WORLD_MGR(EmitterInstance, ApeInstance, 18ApeEmitterInstance, 0x150, D_FE_00133FA8)

void EndLoad__8ApeWorld(ApeWorld *self)
{
    ApeInstance *inst;

    self->flags &= ~0x1;
    SetIsLoading__6ApeObjb(0);
    SetLoadingCookedBuffers__16ApeCookedBuffersP16ApeCookedBuffers(0);
    SyncDirty__8ApeWorldb(self, 1);

    if (self->flags & 0x4) {
        PostLoadCallback__18ApeGeomInstanceMgr();

        for (inst = FirstLightInstance(); inst != 0; inst = NextLightInstance(inst)) {
            if (inst->field_F0 == 0) {
                Sync__6ApeObjbT1(inst, 0, 0);
            }
            FindPVS__11ApeInstanceb(inst, 1);
            Register__14ApeLightSetMgrP16ApeLightInstance(inst);
        }

        for (inst = FirstGeomInstance(); inst != 0; inst = NextGeomInstance(inst)) {
            if (inst->field_F0 == 0) {
                Sync__6ApeObjbT1(inst, 0, 0);
            }
            FindPVS__11ApeInstanceb(inst, 1);
            FindLightSet__11ApeInstanceb(inst, 1);
        }

        for (inst = FirstEmitterInstance(); inst != 0; inst = NextEmitterInstance(inst)) {
            if (inst->field_F0 == 0) {
                Sync__6ApeObjbT1(inst, 0, 0);
            }
            FindPVS__11ApeInstanceb(inst, 1);
            FindLightSet__11ApeInstanceb(inst, 1);
        }

        FindFixedGlobals__19ApeLightInstanceMgr();
    }
}
