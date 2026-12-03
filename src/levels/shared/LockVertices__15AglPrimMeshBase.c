struct MeshBuffer {
    void *data;
    unsigned int flags;
};

struct MeshData {
    unsigned char prefix[0x18];
    struct MeshBuffer vertices;
};

struct AglPrimMeshBase {
    struct MeshData *mesh;
};

void *LockVertices__15AglPrimMeshBase(struct AglPrimMeshBase *object)
{
    struct MeshBuffer *buffer = &object->mesh->vertices;

    buffer->flags = (buffer->flags & 0x8FFFFFFFU) | 0x20000000U;
    return buffer->data;
}
