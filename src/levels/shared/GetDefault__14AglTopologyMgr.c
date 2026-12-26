/* GetDefault__14AglTopologyMgr -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default topology, a small sphere with the debug material, built
 * on first use.
 */

typedef unsigned int u32;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                  /* 0x00 */
    ApeLList free;                  /* 0x0C */
    ApeLList blocks;                /* 0x18 */
    int field_24;                   /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const VMethod *vtbl;            /* 0x38 */
} ApeFreeList;

/* The live objects of one class: a free list created on first use. */
typedef struct ObjAllocator {
    ApeFreeList *list;              /* 0x00 */
    u32 count;                      /* 0x04 */
} ObjAllocator;

extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z11AglTopology[];
extern const char D_FE_00129180[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);

typedef struct AglTopology {
    char data[0x140];
} AglTopology;

typedef struct AglMaterial AglMaterial;
typedef struct AglShaderProfile AglShaderProfile;

typedef struct AglSubMesh {
    char pad_00[0x10];
    AglMaterial *material;          /* 0x10 */
} AglSubMesh;

typedef struct ApeHashStr {
    u32 hash;                       /* 0x00 */
} ApeHashStr;

typedef struct DeferredMgrRef {
    ObjAllocator *instance;
} DeferredMgrRef;

extern DeferredMgrRef _t15AglTDeferredMgr1Z11AglTopology$s_pInst;
extern AglTopology *D_FE_00108DC4;
extern const char D_FE_00128D00[];

extern AglTopology *__11AglTopology(AglTopology *self);
extern u32 GenerateHash32__7ApeHashPCc(const char *text);
extern AglShaderProfile *Find__16AglShaderProfileRC10ApeHashStr(const ApeHashStr *name);
extern AglMaterial *Create__14AglMaterialMgrP16AglShaderProfile(AglShaderProfile *profile);
extern AglSubMesh *CreateSphereIdx__14AglSubMeshUtilP11AglMaterialii(AglMaterial *material, int slices, int stacks);
extern void AddMesh__11AglTopologyR10AglSubMeshP11AglMaterial(AglTopology *self, AglSubMesh *mesh, AglMaterial *material);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z11AglTopology;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglTopology), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetList(ObjAllocator *allocator)
{
    if (allocator->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, allocator->count, D_FE_00129180);
        allocator->list = list;
    }
    return allocator->list;
}

/* Allocates a topology from its free list. */
static __inline__ AglTopology *NewTopology(void)
{
    ApeFreeList *list = GetList(_t15AglTDeferredMgr1Z11AglTopology$s_pInst.instance);
    AglTopology *self = ((AglTopology *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) self = __11AglTopology(self);
    return self;
}

static __inline__ AglShaderProfile *FindProfile(const char *text)
{
    ApeHashStr name;

    name.hash = GenerateHash32__7ApeHashPCc(text);
    return Find__16AglShaderProfileRC10ApeHashStr(&name);
}

AglTopology *GetDefault__14AglTopologyMgr(void)
{
    if (D_FE_00108DC4 == 0) {
        AglSubMesh *mesh;

        D_FE_00108DC4 = NewTopology();
        mesh = CreateSphereIdx__14AglSubMeshUtilP11AglMaterialii(
            Create__14AglMaterialMgrP16AglShaderProfile(FindProfile(D_FE_00128D00)), 4, 4);
        AddMesh__11AglTopologyR10AglSubMeshP11AglMaterial(D_FE_00108DC4, mesh, mesh->material);
    }
    return D_FE_00108DC4;
}
