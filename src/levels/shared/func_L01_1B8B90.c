/* func_L01_1B8B90 -- 708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the handle of the mesh with the given signature. A mesh that is not
 * registered yet is looked up by name among the loaded geometry definitions and
 * gets a free handle; the instance of that name is hidden.
 */

typedef struct ApeObjVtbl {
    char pad_00[0x18];
    short getNameDelta;                     /* 0x18 */
    short getNameIndex;
    const char *(*getName)(void *self);     /* 0x1C */
} ApeObjVtbl;

typedef struct ApeGeomDef {
    char pad_00[0xC];
    ApeObjVtbl *vtbl;                       /* 0x0C */
    char pad_10[0x50];
    unsigned int hash;                      /* 0x60 */
    char pad_64[0x3C];
} ApeGeomDef;

typedef struct ApeGeomInstance {
    char pad_00[0xC8];
    unsigned int hash;                      /* 0xC8 */
    char pad_CC[0x84];
} ApeGeomInstance;

typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const void *vtable;                     /* 0x38 */
} ApeFreeList;

typedef struct ApeTWorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} ApeTWorldMgr;

typedef struct WorldMgrRef { ApeTWorldMgr *instance; } WorldMgrRef;

/* One loaded mesh: the signature it was asked for and its definition. */
typedef struct MeshResource {
    unsigned int signature;                 /* 0x00 */
    ApeGeomDef *def;                        /* 0x04 */
} MeshResource;

typedef struct GeomKey {
    unsigned int hash;                      /* 0x00 */
    char pad_04[4];
} GeomKey;

#define INVALID_MESH 0xFFFFFFFF

extern WorldMgrRef _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern WorldMgrRef _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern MeshResource gENG_InstanceResources[];
extern const char _vt$11ApeFreeList[];
extern const char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern const char _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern const char D_L01_002BB240[];
extern const char D_L01_002BB290[];
extern const char D_L01_002BB338[];
extern const char D_L01_002BB3D8[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(ApeFreeList *self, ApeGeomDef *def);
extern ApeGeomInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *self);
extern ApeGeomInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(ApeFreeList *self, ApeGeomInstance *inst);
extern unsigned int GDEMESH_FindMesh__FUi(unsigned int signature);
extern unsigned int GDEMESH_GetFreeMeshResourceHandle__Fv(void);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

static __inline__ const char *GetName(ApeGeomDef *def)
{
    return def->vtbl->getName((char *)def + def->vtbl->getNameDelta);
}

/* Builds the free list of the geometry definitions the first time it is needed. */
static __inline__ void CreateDefList(ApeTWorldMgr *mgr)
{
    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        const char *name = D_L01_002BB240;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->name = name;
        list->field24 = 0;
        list->vtable = _vt$t12ApeTFreeList1Z10ApeGeomDef;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(ApeGeomDef), count, 0, 0);
        mgr->list = list;
    }
}

/* Builds the free list of the geometry instances the first time it is needed. */
static __inline__ void CreateInstanceList(ApeTWorldMgr *mgr)
{
    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        const char *name = D_L01_002BB290;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->name = name;
        list->field24 = 0;
        list->vtable = _vt$t12ApeTFreeList1Z15ApeGeomInstance;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(ApeGeomInstance), count, 0, 0);
        mgr->list = list;
    }
}

static __inline__ ApeGeomDef *FindDefInMgr(ApeTWorldMgr *mgr, const unsigned int *key)
{
    ApeGeomDef *def;

    for (def = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); def != 0;
         def = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, def)) {
        unsigned int hash = *key;

        if (def->hash == hash) {
            return def;
        }
    }
    return 0;
}

static __inline__ ApeGeomDef *FindDefByKey(const unsigned int *key)
{
    ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst.instance;

    CreateDefList(mgr);
    return FindDefInMgr(mgr, key);
}

/* Finds a loaded geometry definition by name and reports it in the log. */
static __inline__ ApeGeomDef *FindDef(const char *name)
{
    GeomKey key;
    ApeGeomDef *def;

    key.hash = GenerateHash32__7ApeHashPCc(name);
    def = FindDefByKey(&key.hash);
    if (def != 0) {
        Printf__6ApeLogPCce(D_L01_002BB3D8, GetName(def), name);
    }
    return def;
}

static __inline__ ApeGeomInstance *FindInstanceInMgr(ApeTWorldMgr *mgr, const unsigned int *key)
{
    ApeGeomInstance *inst;

    for (inst = GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(mgr->list); inst != 0;
         inst = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, inst)) {
        if (inst->hash == *key) {
            return inst;
        }
    }
    return 0;
}

static __inline__ ApeGeomInstance *FindInstanceByKey(const unsigned int *key)
{
    ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance;

    CreateInstanceList(mgr);
    return FindInstanceInMgr(mgr, key);
}

static __inline__ ApeGeomInstance *FindInstance(const char *name)
{
    GeomKey key;

    key.hash = GenerateHash32__7ApeHashPCc(name);
    return FindInstanceByKey(&key.hash);
}

unsigned int func_L01_1B8B90(unsigned int signature, int type, const char *name)
{
    unsigned int handle;
    ApeGeomDef *def;

    if (signature == 0) {
        return INVALID_MESH;
    }
    handle = GDEMESH_FindMesh__FUi(signature);
    if (handle != INVALID_MESH) {
        return handle;
    }
    def = FindDef(name);
    if (def != 0) {
        handle = GDEMESH_GetFreeMeshResourceHandle__Fv();
        if (handle != INVALID_MESH) {
            ApeGeomInstance *inst;

            gENG_InstanceResources[handle].def = def;
            gENG_InstanceResources[handle].signature = signature;
            inst = FindInstance(name);
            if (inst != 0) {
                SetVisible__6ApeObjbT1(inst, 0, 0);
            }
        } else {
            Warn__6ApeLogPCce(D_L01_002BB338);
        }
    }
    return handle;
}
