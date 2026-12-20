/* ReleaseVerts__14AglSubMeshBase -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the two vertex buffers of a sub-mesh and marks both as empty with
 * the 0x10000000 flag word.
 */

typedef struct AgxBuffer {
    void *data;                 /* 0x00 */
    unsigned int flags;         /* 0x04 */
} AgxBuffer;

typedef struct AglSubMeshBase {
    char pad_00[0x18];
    AgxBuffer vertBuf0;         /* 0x18 */
    char pad_20[0x04];
    AgxBuffer vertBuf1;         /* 0x24 */
} AglSubMeshBase;

extern void Free__9AgxBuffer(AgxBuffer *self);

void ReleaseVerts__14AglSubMeshBase(AglSubMeshBase *self)
{
    AgxBuffer *buf0;
    AgxBuffer *buf1;

    buf0 = &self->vertBuf0;
    buf1 = &self->vertBuf1;
    Free__9AgxBuffer(buf0);
    Free__9AgxBuffer(buf1);
    buf0->data = 0;
    buf0->flags = 0x10000000;
    buf1->data = 0;
    buf1->flags = 0x10000000;
}
