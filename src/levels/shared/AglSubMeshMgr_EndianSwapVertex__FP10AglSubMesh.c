/* AglSubMeshMgr_EndianSwapVertex__FP10AglSubMesh -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swaps the byte order of the vertices of a mesh, one array for every vertex element that
 * it has.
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

extern int D_FE_00108CB8[];
extern AgxVertexElement *FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(AgxVertexDecl *decl, int usage, unsigned int index);
extern void AglSubMeshMgr_EndianSwapArray__FUiPfUiUi(unsigned int count, float *values, unsigned int size, unsigned int stride);
extern void AglSubMeshMgr_EndianSwapArray__FUiPUsUiUi(unsigned int count, unsigned short *values, unsigned int size, unsigned int stride);
extern void AglSubMeshMgr_EndianSwapArray__FUiPUiUiUi(unsigned int count, unsigned int *values, unsigned int size, unsigned int stride);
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

void AglSubMeshMgr_EndianSwapVertex__FP10AglSubMesh(AglSubMesh *mesh)
{
    char *data = LockBuffer(&mesh->vertices, 3);
    AgxVertexDecl *decl = mesh->decl;
    unsigned int count = mesh->vertexCount;
    unsigned int i;

    for (i = 0; i < 10; i++) {
        AgxVertexElement *element = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(decl, D_FE_00108CB8[i], 0);

        if (element != 0) {
            char *values = data + element->offset;

            switch (element->type) {
            case 0:
                AglSubMeshMgr_EndianSwapArray__FUiPfUiUi(count, (float *)values, 1, decl->stride);
                break;
            case 1:
                AglSubMeshMgr_EndianSwapArray__FUiPfUiUi(count, (float *)values, 2, decl->stride);
                break;
            case 2:
                AglSubMeshMgr_EndianSwapArray__FUiPfUiUi(count, (float *)values, 3, decl->stride);
                break;
            case 3:
                AglSubMeshMgr_EndianSwapArray__FUiPfUiUi(count, (float *)values, 4, decl->stride);
                break;
            case 14:
                AglSubMeshMgr_EndianSwapArray__FUiPUsUiUi(count, (unsigned short *)values, 2, decl->stride);
                break;
            case 10:
                AglSubMeshMgr_EndianSwapArray__FUiPUsUiUi(count, (unsigned short *)values, 2, decl->stride);
                break;
            case 12:
            case 16:
                AglSubMeshMgr_EndianSwapArray__FUiPUsUiUi(count, (unsigned short *)values, 4, decl->stride);
                break;
            case 5:
                if (D_FE_00108CB8[i] == 3)
                    AglSubMeshMgr_EndianSwapArray__FUiPUiUiUi(count, (unsigned int *)values, 1, decl->stride);
                break;
            }
        }
    }
    UnlockBuffer(&mesh->vertices);
}
