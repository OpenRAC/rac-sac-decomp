/* Store the raw word from a shader parameter. */

union ShaderWord {
    unsigned int bits;
};

struct AglMaterialBase {
    unsigned char prefix[0x8C];
    unsigned int *shaderData;
    void *animationData;
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void SetShaderParam__15AglMaterialBaseUiG7union32(
    struct AglMaterialBase *material, unsigned int index, union ShaderWord value)
{
    if (!material->shaderData)
        material->shaderData = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 16);
    material->shaderData[index] = value.bits;
}
