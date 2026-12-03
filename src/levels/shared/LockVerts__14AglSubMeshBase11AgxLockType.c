struct MeshBuffer {
    void *data;
    unsigned int flags;
};

struct AglSubMeshBase {
    unsigned char reserved[0x18];
    struct MeshBuffer vertices;
};

void *LockVerts__14AglSubMeshBase11AgxLockType(struct AglSubMeshBase *mesh, int lock_type)
{
    struct MeshBuffer *buffer = &mesh->vertices;

    buffer->flags = (buffer->flags & 0x8FFFFFFFU) | ((lock_type & 7U) << 28);
    return mesh->vertices.data;
}
