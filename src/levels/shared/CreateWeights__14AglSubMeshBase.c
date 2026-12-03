/* Allocate the submesh's weight storage. */

struct AglSubMeshBase {
    unsigned char prefix[0x20];
    unsigned int weightCount;
    unsigned char padding[0x10];
    void *weights;
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void CreateWeights__14AglSubMeshBase(struct AglSubMeshBase *mesh)
{
    mesh->weights = _Alloc__6ApeMemUi10ApeMemPooli(mesh->weightCount * 8, 0, 16);
}
