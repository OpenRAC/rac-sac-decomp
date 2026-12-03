/* Release the shadow mesh's owned buffers. */

struct AglShadowMeshBase {
    unsigned char prefix[0x8004];
    void *buffer8004;
    unsigned int field8008;
    void *buffer800C;
    void *buffer8010;
    void *buffer8014;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *allocation, int pool);

void _$_17AglShadowMeshBase(struct AglShadowMeshBase *mesh, int flags)
{
    void *buffer;

    _Free__6ApeMemPv10ApeMemPool(mesh->buffer800C, 0);
    _Free__6ApeMemPv10ApeMemPool(mesh->buffer8014, 0);
    if (mesh->buffer8004)
        _Free__6ApeMemPv10ApeMemPool(mesh->buffer8004, 0);
    buffer = mesh->buffer8010;
    if (buffer)
        _Free__6ApeMemPv10ApeMemPool(buffer, 0);
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(mesh, 0);
}
