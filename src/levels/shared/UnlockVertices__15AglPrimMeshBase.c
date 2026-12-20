/* UnlockVertices__15AglPrimMeshBase -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the vertex buffer is flagged as written by the CPU, flushes its
 * range from the data cache.
 */

typedef struct AglVertexBuffer {
    char pad_00[0x18];
    char *data;                 /* 0x18 */
    unsigned int sizeFlags;     /* 0x1C: low 28 bits size, top 4 bits flags */
} AglVertexBuffer;

typedef struct AglPrimMeshBase {
    AglVertexBuffer *vb;        /* 0x00 */
} AglPrimMeshBase;

extern void SyncDCache(void *start, void *end);

void UnlockVertices__15AglPrimMeshBase(AglPrimMeshBase *self)
{
    AglVertexBuffer *vb = self->vb;
    unsigned int sizeFlags = vb->sizeFlags;

    if ((sizeFlags >> 28) & 2)
        SyncDCache(vb->data, vb->data + (sizeFlags & 0x0FFFFFFF));
}
