/* Allocate shader data on first use. */

struct AglMaterialBase {
    unsigned char prefix[0x8C];
    unsigned int *shaderData;
    void *animationData;
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void CreateShaderData__15AglMaterialBase(struct AglMaterialBase *material)
{
    if (!material->shaderData)
        material->shaderData = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 16);
}
