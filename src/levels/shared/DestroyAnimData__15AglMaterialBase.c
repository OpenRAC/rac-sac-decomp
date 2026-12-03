/* Release the material's animation data. */

struct AglMaterialBase {
    unsigned char prefix[0x8C];
    unsigned int *shaderData;
    void *animationData;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void DestroyAnimData__15AglMaterialBase(struct AglMaterialBase *material)
{
    if (material->animationData) {
        _Free__6ApeMemPv10ApeMemPool(material->animationData, 0);
        material->animationData = 0;
    }
}
