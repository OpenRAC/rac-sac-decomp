/* BuildDisplayList__10AglSubMesh -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the vertices and indices of the sub-mesh to a display list for its shader and
 * keeps a copy of the list.
 */

typedef struct AgxBuffer {
    char *data;                     /* 0x00 */
    unsigned int sizeFlags;         /* 0x04: low 28 bits size, top 4 bits flags */
} AgxBuffer;

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    const char *(*func)();
} VMethod;

typedef struct AglShader {
    const char *name;               /* 0x00 */
    unsigned int id;                /* 0x04 */
} AglShader;

typedef struct AglMaterial {
    char pad_00[0x10];
    AglShader *shader;              /* 0x10 */
} AglMaterial;

typedef struct AglSubMesh {
    char pad_00[0xC];
    const VMethod *vtable;          /* 0x0C */
    AglMaterial *material;          /* 0x10 */
    char pad_14[4];
    AgxBuffer vertices;             /* 0x18 */
    unsigned int numVerts;          /* 0x20 */
    AgxBuffer indices;              /* 0x24 */
    unsigned int numIndices;        /* 0x2C */
    struct AgxVertexDecl *decl;     /* 0x30 */
    char pad_34[4];
    int primType;                   /* 0x38 */
    char pad_3C[0x10];
    void *displayList;              /* 0x4C */
    unsigned int quadwordCount;     /* 0x50 */
    int field_54;                   /* 0x54 */
} AglSubMesh;

typedef struct AglPs2BuildMeshInf {
    void *buffer;                   /* 0x00 */
    char pad_04[0x34];
    int field_38;                   /* 0x38 */
    char pad_3C[0x24];
} AglPs2BuildMeshInf;

extern AglPs2BuildMeshInf *__18AglPs2BuildMeshInfP13AgxVertexDeclPvUiP15AglPs2MeshIndexUi11AgxPrimTypeUi(
    AglPs2BuildMeshInf *self, struct AgxVertexDecl *decl, void *vertices, unsigned int numVerts,
    void *indices, unsigned int numIndices, int primType, unsigned int sourcePrimType);
extern unsigned int BuildDMA__18AglPs2BuildMeshInfUiPCcT2(
    AglPs2BuildMeshInf *self, unsigned int shader, const char *shaderName, const char *meshName);
extern void _$_18AglPs2BuildMeshInf(AglPs2BuildMeshInf *self, int inCharge);
extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(unsigned int alignment, unsigned int bytes, int pool,
                                                 int useReserve);
extern void *memcpy(void *dst, const void *src, unsigned int size);

extern void SyncDCache(void *start, void *end);

static __inline__ void *Lock(AgxBuffer *self, unsigned int lockType)
{
    self->sizeFlags = (self->sizeFlags & 0x8FFFFFFF) | (lockType << 28);
    return self->data;
}

/* Writes a buffer that was locked for writing back to memory. */
static __inline__ void Unlock(AgxBuffer *self)
{
    unsigned int sizeFlags = self->sizeFlags;

    if ((sizeFlags >> 28) & 2)
        SyncDCache(self->data, self->data + (sizeFlags & 0x0FFFFFFF));
}

void BuildDisplayList__10AglSubMesh(AglSubMesh *self)
{
    AglPs2BuildMeshInf build;
    const char *shaderName;
    unsigned int shader;
    unsigned int size;
    void *vertices = Lock(&self->vertices, 1);
    unsigned int numVerts = self->numVerts;
    void *indices = Lock(&self->indices, 1);

    __18AglPs2BuildMeshInfP13AgxVertexDeclPvUiP15AglPs2MeshIndexUi11AgxPrimTypeUi(
        &build, self->decl, vertices, numVerts, indices, self->numIndices, self->primType,
        self->primType);
    shader = self->material->shader->id;
    shaderName = self->material->shader->name;
    self->quadwordCount = BuildDMA__18AglPs2BuildMeshInfUiPCcT2(
        &build, shader, shaderName,
        self->vtable[3].func((char *)self + self->vtable[3].delta));
    size = self->quadwordCount * 16;
    self->displayList = apePs2MemMalloc__FUiUi10ApeMemPoolb(0x40, size, 0, 0);
    memcpy(self->displayList, build.buffer, size);
    self->field_54 = build.field_38;
    Unlock(&self->indices);
    Unlock(&self->vertices);
    _$_18AglPs2BuildMeshInf(&build, 2);
}
