/* SetStreamSource__14AglSubMeshBase -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the sub-mesh's vertex buffer and vertex declaration as the current
 * vertex stream.
 */

typedef struct AglSubMeshBase {
    char pad_00[0x18];
    char vertexBuffer[8];           /* 0x18 AgxBuffer, passed by reference */
    char pad_20[0x10];
    void *vertexDecl;               /* 0x30 */
} AglSubMeshBase;

extern void agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi(void *buffer, void *decl, unsigned int a, unsigned int b);

void SetStreamSource__14AglSubMeshBase(AglSubMeshBase *self)
{
    agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi(self->vertexBuffer, self->vertexDecl, 0, 0);
}
