/* Release the submesh's weight storage and clear its pointer. */

struct AglSubMeshBase {
    unsigned char prefix[0x20];
    unsigned int weightCount;
    unsigned char padding[0x10];
    void *weights;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void ReleaseWeights__14AglSubMeshBase(struct AglSubMeshBase *mesh)
{
    if (mesh->weights) {
        _Free__6ApeMemPv10ApeMemPool(mesh->weights, 0);
        mesh->weights = 0;
    }
}
