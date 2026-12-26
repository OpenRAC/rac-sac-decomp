/* AglSubMeshMgr_Dump__FP10AglSubMesh -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the vertices of a mesh, one array for every vertex element that it has.
 */

typedef struct AgxBuffer {
    void *data;
    unsigned int size : 28;
    unsigned int lock : 3;
    unsigned int flag : 1;
} AgxBuffer;

typedef struct AgxVertexElement {
    int usage;
    unsigned int type;
    unsigned char offset;
} AgxVertexElement;

typedef struct AgxVertexDecl {
    void *elements;
    unsigned short stride : 15;
    unsigned short flag : 1;
} AgxVertexDecl;

typedef struct AglSubMesh {
    char pad0[0x18];
    AgxBuffer vertices;
    unsigned int vertexCount;
    char pad24[0xC];
    AgxVertexDecl *decl;
} AglSubMesh;

typedef struct UsageName {
    int usage;
    const char *name;
} UsageName;

extern UsageName D_FE_00108C68[];
extern const char D_FE_00128FB8[];
extern AgxVertexElement *FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(AgxVertexDecl *decl, int usage, unsigned int index);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void AglSubMeshMgr_DumpArray__FUiPfUiUi(unsigned int count, float *values, unsigned int size, unsigned int stride);
extern void AglSubMeshMgr_DumpArray__FUiPUiUiUi(unsigned int count, unsigned int *values, unsigned int size, unsigned int stride);
extern void SyncDCache(void *start, void *end);

static __inline__ void *LockBuffer(AgxBuffer *buffer, unsigned int lock)
{
    buffer->lock = lock;
    return buffer->data;
}

static __inline__ void UnlockBuffer(AgxBuffer *buffer)
{
    if (buffer->lock & 2)
        SyncDCache(buffer->data, (char *)buffer->data + buffer->size);
}

void AglSubMeshMgr_Dump__FP10AglSubMesh(AglSubMesh *mesh)
{
    char *data = LockBuffer(&mesh->vertices, 1);
    AgxVertexDecl *decl = mesh->decl;
    unsigned int count = mesh->vertexCount;
    unsigned int i;

    for (i = 0; i < 10; i++) {
        AgxVertexElement *element = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(decl, D_FE_00108C68[i].usage, 0);

        if (element != 0) {
            char *values = data + element->offset;

            Printf__6ApeLogPCce(D_FE_00128FB8, D_FE_00108C68[i].name);
            switch (element->type) {
            case 0:
                AglSubMeshMgr_DumpArray__FUiPfUiUi(count, (float *)values, 1, decl->stride);
                break;
            case 1:
                AglSubMeshMgr_DumpArray__FUiPfUiUi(count, (float *)values, 2, decl->stride);
                break;
            case 2:
                AglSubMeshMgr_DumpArray__FUiPfUiUi(count, (float *)values, 3, decl->stride);
                break;
            case 3:
                AglSubMeshMgr_DumpArray__FUiPfUiUi(count, (float *)values, 4, decl->stride);
                break;
            case 5:
                AglSubMeshMgr_DumpArray__FUiPUiUiUi(count, (unsigned int *)values, 1, decl->stride);
                break;
            }
        }
    }
    UnlockBuffer(&mesh->vertices);
}
