/* Store one shader parameter, allocating the table on first use. */

struct AglMaterialBase {
    unsigned char prefix[0x8C];
    unsigned int *shaderData;
    void *animationData;
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void SetShaderParam__15AglMaterialBaseUiUi(
    struct AglMaterialBase *material, unsigned int index, unsigned int word)
{
    if (!material->shaderData)
        material->shaderData = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 16);
    material->shaderData[index] = word;
}
