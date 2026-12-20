/* UnlockIndices__15AglPrimMeshBase -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flushes the data cache over the index buffer when it is marked as written.
 */

struct MeshBuffer {
    char *data;
    unsigned int flags;
};

struct MeshData {
    char pad_00[0x24];
    struct MeshBuffer indices; /* 0x24 */
};

struct AglPrimMeshBase {
    struct MeshData *mesh; /* 0x00 */
};

extern void SyncDCache(void *start, void *end);

void UnlockIndices__15AglPrimMeshBase(struct AglPrimMeshBase *self)
{
    struct MeshBuffer *buffer = &self->mesh->indices;
    unsigned int flags = buffer->flags;

    if ((flags >> 28) & 2)
        SyncDCache(buffer->data, buffer->data + (flags & 0x0FFFFFFF));
}
