/* PostLoadCallback__18ApeGeomInstanceMgr -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After a level is loaded, finds the instances that stand for another one, the
 * instance whose name hash is that of their definition, and turns them into
 * copies of it: its children, lights and particles are cloned, the copy keeps its
 * own visibility and mirror flags, and the original is hidden.  Every instance is
 * marked as done.  When the free list of the class is created, the table of its
 * base class is stored first and then replaced.  The object that CloneChildren returns is
 * not used.
 */

typedef unsigned int u32;
typedef unsigned long long u64;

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
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

typedef struct ApeGeomDef {
    char pad_00[0x60];
    u32 nameHash;                           /* 0x60 */
} ApeGeomDef;

typedef struct ApeGeomInstance {
    char pad_000[0xA0];
    u64 objFlags;                           /* 0x0A0 */
    char pad_0A8[0x20];
    u32 nameHash;                           /* 0x0C8 */
    ApeGeomDef *def;                        /* 0x0CC */
    char pad_0D0[0x60];
    union {
        u64 all;
        struct {
            u64 low : 51;
            u64 resolved : 1;
        } bits;
    } flags;                                /* 0x130 */
} ApeGeomInstance;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern ApeGeomInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *list);
extern ApeGeomInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(
    ApeFreeList *list, ApeGeomInstance *object);
extern void Copy__15ApeGeomInstanceRC15ApeGeomInstanceQ26ApeObj10ECopyFlags(
    ApeGeomInstance *self, const ApeGeomInstance *source, int flags);
extern ApeGeomInstance *CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(
    ApeGeomInstance *self, int flags, ApeGeomInstance *parent);
extern void SetVisible__6ApeObjbT1(ApeGeomInstance *self, int visible, int recurse);
extern void SetMirror__6ApeObjbT1(ApeGeomInstance *self, int mirror, int recurse);
extern void CloneLightsAndParticleChildrenDefs__18ApeGeomInstanceMgrP6ApeObj(ApeGeomInstance *object);

extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern const char D_FE_00133F48[];
extern WorldMgrRef _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;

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

static __inline__ ApeGeomInstance *GetFirst(WorldMgr *mgr)
{
    return GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(GetAllocator(mgr));
}

static __inline__ ApeGeomInstance *GetNext(WorldMgr *mgr, ApeGeomInstance *object)
{
    return GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->allocator, object);
}

/* The instance with the given name hash, or null. */
static __inline__ ApeGeomInstance *Find(WorldMgr *mgr, const u32 *nameHash)
{
    ApeGeomInstance *object;

    for (object = GetFirst(mgr); object != 0; object = GetNext(mgr, object)) {
        if (object->nameHash == *nameHash) return object;
    }
    return 0;
}

static __inline__ unsigned char IsResolved(const ApeGeomInstance *self)
{
    return (unsigned char)(self->flags.all >> 51) & 1;
}

static __inline__ int IsVisible(const ApeGeomInstance *self)
{
    return (int)(self->objFlags >> 32) & 1;
}

static __inline__ int IsMirror(const ApeGeomInstance *self)
{
    return (int)(self->objFlags >> 33) & 1;
}

static __inline__ void SetResolved(ApeGeomInstance *self, int resolved)
{
    self->flags.bits.resolved = resolved;
}

void PostLoadCallback__18ApeGeomInstanceMgr(void)
{
    ApeGeomInstance *object;

    for (object = GetFirst(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance); object != 0;
         object = GetNext(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance, object)) {
        if (!IsResolved(object)) {
            ApeGeomInstance *source =
                Find(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance, &object->def->nameHash);

            if (source != 0 && source != object && object->nameHash != object->def->nameHash
                && source->def->nameHash == source->nameHash) {
                int visible = IsVisible(object);
                int mirror = IsMirror(object);

                Copy__15ApeGeomInstanceRC15ApeGeomInstanceQ26ApeObj10ECopyFlags(object, source, 0x39);
                CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(source, 5, object);
                SetVisible__6ApeObjbT1(object, visible, 1);
                SetMirror__6ApeObjbT1(object, mirror, 1);
                CloneLightsAndParticleChildrenDefs__18ApeGeomInstanceMgrP6ApeObj(object);
                SetVisible__6ApeObjbT1(source, 0, 1);
            }
            SetResolved(object, 1);
        }
    }
}
