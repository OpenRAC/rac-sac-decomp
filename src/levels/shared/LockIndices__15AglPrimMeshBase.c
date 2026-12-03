struct MeshBuffer {
    void *data;
    unsigned int flags;
};

struct MeshData {
    unsigned char prefix[0x24];
    struct MeshBuffer indices;
};

struct AglPrimMeshBase {
    struct MeshData *mesh;
};

void *LockIndices__15AglPrimMeshBase(struct AglPrimMeshBase *object)
{
    struct MeshBuffer *buffer = &object->mesh->indices;

    buffer->flags = (buffer->flags & 0x8FFFFFFFU) | 0x20000000U;
    return buffer->data;
}
