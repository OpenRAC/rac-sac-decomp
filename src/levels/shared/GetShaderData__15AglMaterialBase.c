/* GetShaderData__15AglMaterialBase -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the material's shader data, allocating it on first use.
 */

typedef struct AglMaterialBase {
    char pad_00[0x8C];
    void *shaderData;           /* 0x8C */
} AglMaterialBase;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void *GetShaderData__15AglMaterialBase(AglMaterialBase *self)
{
    if (!self->shaderData)
        self->shaderData = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 16);
    return self->shaderData;
}
