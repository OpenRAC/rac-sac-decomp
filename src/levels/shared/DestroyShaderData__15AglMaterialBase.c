/* Release the material's shader data. */

struct AglMaterialBase {
    unsigned char prefix[0x8C];
    unsigned int *shaderData;
    void *animationData;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void DestroyShaderData__15AglMaterialBase(struct AglMaterialBase *material)
{
    if (material->shaderData) {
        _Free__6ApeMemPv10ApeMemPool(material->shaderData, 0);
        material->shaderData = 0;
    }
}
