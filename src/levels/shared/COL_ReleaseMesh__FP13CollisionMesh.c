/* Free the mesh's buffers in their original release order. */

struct CollisionMesh {
    unsigned char prefix[8];
    void *buffer08;
    void *buffer0C;
    unsigned int field10;
    void *buffer14;
    void *buffer18;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *allocation, int pool);

void COL_ReleaseMesh__FP13CollisionMesh(struct CollisionMesh *mesh)
{
    if (mesh->buffer14)
        _Free__6ApeMemPv10ApeMemPool(mesh->buffer14, 0);
    if (mesh->buffer18)
        _Free__6ApeMemPv10ApeMemPool(mesh->buffer18, 0);
    if (mesh->buffer0C)
        _Free__6ApeMemPv10ApeMemPool(mesh->buffer0C, 0);
    if (mesh->buffer08)
        _Free__6ApeMemPv10ApeMemPool(mesh->buffer08, 0);
    _Free__6ApeMemPv10ApeMemPool(mesh, 0);
}
