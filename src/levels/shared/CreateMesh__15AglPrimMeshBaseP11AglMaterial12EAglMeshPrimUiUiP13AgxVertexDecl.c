/* CreateMesh__15AglPrimMeshBaseP11AglMaterial12EAglMeshPrimUiUiP13AgxVertexDecl -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a submesh with room for the given numbers of vertices and indices and
 * attaches the vertex declaration and the material.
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
    void *(*func)();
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

typedef struct DeferredMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
} DeferredMgr;

typedef struct DeferredMgrRef {
    DeferredMgr *instance;
} DeferredMgrRef;

typedef struct AgxBuffer {
    void *data;                             /* 0x00 */
    u32 flags;                              /* 0x04 */
} AgxBuffer;

typedef struct AgxVertexDecl {
    void *elements;                         /* 0x00 */
    unsigned short stride : 15;             /* 0x04 */
    unsigned short isCustom : 1;
} AgxVertexDecl;

typedef struct AglMaterial AglMaterial;

typedef struct AglSubMesh {
    char pad_00[0x10];
    AglMaterial *material;                  /* 0x10 */
    int field_14;                           /* 0x14 */
    AgxBuffer vertexBuffer;                 /* 0x18 */
    u32 numVertices;                        /* 0x20 */
    AgxBuffer indexBuffer;                  /* 0x24 */
    u32 numIndices;                         /* 0x2C */
    AgxVertexDecl *vertexDecl;              /* 0x30 */
    int field_34;                           /* 0x34 */
    int primType;                           /* 0x38 */
    char pad_3C[0x1C];
} AglSubMesh;

extern DeferredMgrRef _t15AglTDeferredMgr1Z10AglSubMesh$s_pInst;
extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z10AglSubMesh[];
extern const char D_FE_00129028[];
extern const int D_FE_00108DD8[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern AglSubMesh *__10AglSubMesh(AglSubMesh *self);
extern void Alloc__9AgxBufferUiUi(AgxBuffer *self, u32 size, u32 alignment);
extern void *__as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(AglMaterial **self, AglMaterial *value);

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
    list->vtbl = _vt$t12ApeTFreeList1Z10AglSubMesh;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglSubMesh), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(DeferredMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00129028);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

/* Allocates a submesh from the free list of its class. */
static __inline__ AglSubMesh *NewSubMesh(void)
{
    ApeFreeList *list = GetAllocator(_t15AglTDeferredMgr1Z10AglSubMesh$s_pInst.instance);
    AglSubMesh *self = list->vtbl[3].func((char *)list + list->vtbl[3].delta);

    if (self != 0)
        self = __10AglSubMesh(self);
    return self;
}

AglSubMesh *CreateMesh__15AglPrimMeshBaseP11AglMaterial12EAglMeshPrimUiUiP13AgxVertexDecl(
    AglMaterial *material, int prim, u32 numVertices, u32 numIndices, AgxVertexDecl *decl)
{
    int primType = D_FE_00108DD8[prim];
    AglSubMesh *mesh = NewSubMesh();

    mesh->vertexDecl = decl;
    Alloc__9AgxBufferUiUi(&mesh->vertexBuffer, numVertices * decl->stride, 0x40);
    mesh->numVertices = numVertices;
    if (numIndices != 0)
        Alloc__9AgxBufferUiUi(&mesh->indexBuffer, numIndices * 2, 0x40);
    mesh->numIndices = numIndices;
    mesh->primType = primType;
    __as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(&mesh->material, material);
    return mesh;
}
