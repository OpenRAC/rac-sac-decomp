/* CreateCube__14AglSubMeshUtilP11AglMaterial -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the sub-mesh of the twelve edges of a white unit cube around the origin,
 * drawn as indexed lines with the given material.
 */

struct AglMaterial;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void *(*call)(void *self);      /* 0x04 */
} VirtualEntry;

typedef struct ApeFreeList {
    ApeLList lists[3];              /* 0x00 */
    void *field_24;                 /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const VirtualEntry *vtable;     /* 0x38 */
} ApeFreeList;

/* Pool of sub-meshes, made when the first one is asked for. */
typedef struct SubMeshMgr {
    ApeFreeList *freeList;          /* 0x00 */
    unsigned int count;             /* 0x04 */
} SubMeshMgr;

typedef struct AgxBuffer {
    void *data;                     /* 0x00 */
    unsigned int sizeFlags;         /* 0x04: low 28 bits size, top 4 bits flags */
} AgxBuffer;

typedef struct AglVtxDecl {
    char pad_00[4];
    unsigned short stride : 15;     /* 0x04 */
    unsigned short : 1;
} AglVtxDecl;

typedef struct AglSubMesh {
    char pad_00[0x10];
    struct AglMaterial *material;   /* 0x10 */
    const char *name;               /* 0x14 */
    AgxBuffer vertices;             /* 0x18 */
    unsigned int numVertices;       /* 0x20 */
    AgxBuffer indices;              /* 0x24 */
    unsigned int numIndices;        /* 0x2C */
    AglVtxDecl *vertexDecl;         /* 0x30 */
    char pad_34[4];
    int primType;                   /* 0x38 */
    char pad_3C[0x1C];
} AglSubMesh;

typedef struct AglVtxRGBA {
    unsigned char red, green, blue, alpha;
} AglVtxRGBA;

typedef struct MeshVertex {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    AglVtxRGBA color;               /* 0x0C */
    unsigned short u;               /* 0x10 */
    unsigned short v;               /* 0x12 */
} MeshVertex;

extern SubMeshMgr *_t15AglTDeferredMgr1Z10AglSubMesh$s_pInst;
extern const char D_FE_00129028[];
extern const VirtualEntry _vt$11ApeFreeList[];
extern const VirtualEntry _vt$t12ApeTFreeList1Z10AglSubMesh[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern AglSubMesh *__10AglSubMesh(AglSubMesh *self);
extern AglVtxDecl *GetVertexDecl__14AglSubMeshUtilb(int indexed);
extern void Alloc__9AgxBufferUiUi(AgxBuffer *self, unsigned int size, unsigned int alignment);
extern void *__as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(struct AglMaterial **reference, struct AglMaterial *value);
extern void Set__10AglVtxRGBAUi(AglVtxRGBA *self, unsigned int color);
extern void Set__10AglVtxRGBARC10AglVtxRGBA(AglVtxRGBA *self, const AglVtxRGBA *other);
extern void SyncDCache(void *start, void *end);
extern void PreProcess__14AglSubMeshBase(AglSubMesh *self);

static __inline__ void ApeFreeList_ctor(ApeFreeList *self, const char *name)
{
    self->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&self->lists[0]);
    Reset__8ApeLList(&self->lists[1]);
    Reset__8ApeLList(&self->lists[2]);
    self->name = name;
    self->field_24 = 0;
}

static __inline__ ApeFreeList *SubMeshList_ctor(ApeFreeList *self, const char *name, unsigned int count)
{
    ApeFreeList_ctor(self, name);
    self->vtable = _vt$t12ApeTFreeList1Z10AglSubMesh;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(self, sizeof(AglSubMesh), count, 0, 0);
    return self;
}

static __inline__ void *AllocElement(ApeFreeList *self)
{
    const VirtualEntry *entry = &self->vtable[3];

    return entry->call((char *)self + entry->delta);
}

static __inline__ AglSubMesh *NewSubMesh(SubMeshMgr *mgr)
{
    AglSubMesh *mesh;

    if (mgr->freeList == 0)
        mgr->freeList = SubMeshList_ctor(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 0x10),
                                         D_FE_00129028, mgr->count);
    mesh = AllocElement(mgr->freeList);
    if (mesh != 0)
        mesh = __10AglSubMesh(mesh);
    return mesh;
}

/* Marks the vertices as being written by the CPU. */
static __inline__ void *LockVertices(AglSubMesh *mesh)
{
    AgxBuffer *buffer = &mesh->vertices;

    buffer->sizeFlags = (buffer->sizeFlags & 0x8FFFFFFF) | 0x20000000;
    return mesh->vertices.data;
}

/* Flushes the vertices when the CPU has written them. */
static __inline__ void UnlockVertices(AglSubMesh *mesh)
{
    AgxBuffer *buffer = &mesh->vertices;
    unsigned int sizeFlags = buffer->sizeFlags;

    if ((sizeFlags >> 28) & 2)
        SyncDCache(mesh->vertices.data, (char *)mesh->vertices.data + (sizeFlags & 0x0FFFFFFF));
}

static __inline__ void SetColor(MeshVertex *vertex, unsigned int packed)
{
    AglVtxRGBA color;

    Set__10AglVtxRGBAUi(&color, packed);
    Set__10AglVtxRGBARC10AglVtxRGBA(&vertex->color, &color);
}

extern const char D_FE_00129170[];
extern unsigned char D_FE_00108D48[12][2];

static __inline__ unsigned short *LockIndices(AglSubMesh *mesh)
{
    AgxBuffer *buffer = &mesh->indices;

    buffer->sizeFlags = (buffer->sizeFlags & 0x8FFFFFFF) | 0x20000000;
    return mesh->indices.data;
}

static __inline__ void UnlockIndices(AglSubMesh *mesh)
{
    AgxBuffer *buffer = &mesh->indices;
    unsigned int sizeFlags = buffer->sizeFlags;

    if ((sizeFlags >> 28) & 2)
        SyncDCache(mesh->indices.data, (char *)mesh->indices.data + (sizeFlags & 0x0FFFFFFF));
}

static __inline__ void PutIndex(unsigned short **out, unsigned short index)
{
    *(*out)++ = index;
}

AglSubMesh *CreateCube__14AglSubMeshUtilP11AglMaterial(struct AglMaterial *material)
{
    unsigned int numVertices = 8;
    unsigned int numIndices = 24;
    AglSubMesh *mesh = NewSubMesh(_t15AglTDeferredMgr1Z10AglSubMesh$s_pInst);
    MeshVertex *vertex;
    unsigned short *index;
    int i;
    unsigned int edge;

    mesh->name = D_FE_00129170;
    mesh->vertexDecl = GetVertexDecl__14AglSubMeshUtilb(1);
    Alloc__9AgxBufferUiUi(&mesh->vertices, mesh->vertexDecl->stride * numVertices, 0x40);
    mesh->numVertices = numVertices;
    Alloc__9AgxBufferUiUi(&mesh->indices, numIndices * sizeof(unsigned short), 0x40);
    mesh->primType = 1;
    mesh->numIndices = numIndices;
    __as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(&mesh->material, material);

    vertex = LockVertices(mesh);
    for (i = 0; i < 8; i++) {
        SetColor(vertex, 0xFFFFFFFF);
        vertex->x = (i & 1) ? -0.5f : 0.5f;
        vertex->y = (i & 2) ? -0.5f : 0.5f;
        vertex->z = (i & 4) ? -0.5f : 0.5f;
        vertex->u = 0;
        vertex->v = 0;
        vertex++;
    }
    UnlockVertices(mesh);

    index = LockIndices(mesh);
    for (edge = 0; edge < 12; edge++) {
        PutIndex(&index, D_FE_00108D48[edge][0]);
        PutIndex(&index, D_FE_00108D48[edge][1]);
    }
    UnlockIndices(mesh);
    PreProcess__14AglSubMeshBase(mesh);
    return mesh;
}
