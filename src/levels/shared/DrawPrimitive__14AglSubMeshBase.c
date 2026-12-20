/* DrawPrimitive__14AglSubMeshBase -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Issues an indexed draw (binding the index buffer first) when the
 * sub-mesh has indices, otherwise a plain primitive draw.
 *
 * Adapted from rac-sac-decomp src/levels/shared/DrawMesh__14AglSubMeshBaseR22AglSubMeshRenderParams.c.
 */

typedef struct AglSubMeshBase AglSubMeshBase;

struct AglSubMeshBase
{
    char pad_00[0x20];              /* 0x00 */
    unsigned int field20;           /* 0x20 */
    char indexBuffer[8];            /* 0x24 AgxBuffer, passed by reference */
    int numIndices;                 /* 0x2C */
    char pad_30[0x8];              /* 0x30 */
    int primType;                   /* 0x38 */
};

extern void agxIndexBufferSet__FR9AgxBuffer(void *buffer);
extern void agxDrawIndexedPrimitive__F11AgxPrimTypeUiUi(int type, unsigned int first, unsigned int count);
extern void agxDrawPrimitive__F11AgxPrimTypeUiUi(int type, unsigned int first, unsigned int count);

void DrawPrimitive__14AglSubMeshBase(AglSubMeshBase *self)
{
    if (self->numIndices != 0) {
        agxIndexBufferSet__FR9AgxBuffer(self->indexBuffer);
        agxDrawIndexedPrimitive__F11AgxPrimTypeUiUi(self->primType, self->numIndices, self->field20);
    } else {
        agxDrawPrimitive__F11AgxPrimTypeUiUi(self->primType, self->field20, 0);
    }
}
