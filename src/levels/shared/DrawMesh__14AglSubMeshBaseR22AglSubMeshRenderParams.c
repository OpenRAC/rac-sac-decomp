/* DrawMesh__14AglSubMeshBaseR22AglSubMeshRenderParams -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the vertex buffer and declaration, then issues an indexed draw
 * when the sub-mesh has indices (binding its index buffer first) or a
 * plain primitive draw otherwise.
 */

typedef struct AglSubMeshBase AglSubMeshBase;

struct AglSubMeshBase
{
    char pad_00[0x18];              /* 0x00 */
    char vertexBuffer[8];           /* 0x18 AgxBuffer, passed by reference */
    unsigned int field20;           /* 0x20 */
    char indexBuffer[8];            /* 0x24 AgxBuffer, passed by reference */
    int numIndices;                 /* 0x2C */
    void *vertexDecl;               /* 0x30 */
    char pad_34[0x4];               /* 0x34 */
    int primType;                   /* 0x38 */
};

extern void agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi(void *buffer, void *decl, unsigned int a, unsigned int b);
extern void agxIndexBufferSet__FR9AgxBuffer(void *buffer);
extern void agxDrawIndexedPrimitive__F11AgxPrimTypeUiUi(int type, unsigned int first, unsigned int count);
extern void agxDrawPrimitive__F11AgxPrimTypeUiUi(int type, unsigned int first, unsigned int count);

void DrawMesh__14AglSubMeshBaseR22AglSubMeshRenderParams(AglSubMeshBase *self, void *renderParams)
{
    agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi(self->vertexBuffer, self->vertexDecl, 0, 0);
    if (self->numIndices != 0) {
        agxIndexBufferSet__FR9AgxBuffer(self->indexBuffer);
        agxDrawIndexedPrimitive__F11AgxPrimTypeUiUi(self->primType, self->numIndices, self->field20);
    } else {
        agxDrawPrimitive__F11AgxPrimTypeUiUi(self->primType, self->field20, 0);
    }
}
