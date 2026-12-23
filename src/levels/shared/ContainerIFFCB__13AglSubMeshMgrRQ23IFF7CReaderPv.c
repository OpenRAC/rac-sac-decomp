/* ContainerIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a sub-mesh, adds it to the topology that holds it, and reads its chunks.
 */

typedef struct CReader CReader;
typedef struct AglTopology AglTopology;
struct AglMaterial;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)();                 /* 0x04 */
} VMethod;

typedef void *(*AllocFunc)(void *self);

typedef struct ApeFreeList {
    ApeLList used;                  /* 0x00 */
    ApeLList free;                  /* 0x0C */
    ApeLList blocks;                /* 0x18 */
    int field_24;                   /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const VMethod *vtbl;            /* 0x38 */
} ApeFreeList;

/* Pool of sub-meshes, made when it is first needed. */
typedef struct SubMeshMgr {
    ApeFreeList *allocator;         /* 0x00 */
    unsigned int count;             /* 0x04 */
} SubMeshMgr;

typedef struct SubMeshMgrRef {
    SubMeshMgr *instance;
} SubMeshMgrRef;

typedef struct AglSubMesh {
    char pad_00[0xC];
    const VMethod *vtbl;            /* 0x0C */
    struct AglMaterial *material;   /* 0x10 */
    char pad_14[0x44];
} AglSubMesh;

extern SubMeshMgrRef _t15AglTDeferredMgr1Z10AglSubMesh$s_pInst;
extern const char D_FE_00129028[];
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z10AglSubMesh[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern AglSubMesh *__10AglSubMesh(AglSubMesh *self);
extern AglTopology *ApeBaseObjCast__H1Z11AglTopology_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void AddMesh__11AglTopologyR10AglSubMeshP11AglMaterial(AglTopology *self, AglSubMesh *mesh, struct AglMaterial *material);
extern void Process__Q23IFF7CReaderPv(CReader *reader, void *object);
extern void PreProcess__14AglSubMeshBase(AglSubMesh *self);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, unsigned int count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z10AglSubMesh;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglSubMesh), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(SubMeshMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00129028);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

static __inline__ AglSubMesh *NewSubMesh(SubMeshMgr *mgr)
{
    ApeFreeList *list = GetAllocator(mgr);
    AglSubMesh *mesh = ((AllocFunc)list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (mesh != 0)
        mesh = __10AglSubMesh(mesh);
    return mesh;
}

int ContainerIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *parent)
{
    AglSubMesh *mesh = NewSubMesh(_t15AglTDeferredMgr1Z10AglSubMesh$s_pInst.instance);

    AddMesh__11AglTopologyR10AglSubMeshP11AglMaterial(
        ApeBaseObjCast__H1Z11AglTopology_Pv15ApeEBaseObjType_PX01(parent, 3), mesh, mesh->material);
    mesh->vtbl[2].func((char *)mesh + mesh->vtbl[2].delta);
    Process__Q23IFF7CReaderPv(reader, mesh);
    PreProcess__14AglSubMeshBase(mesh);
    return 1;
}
