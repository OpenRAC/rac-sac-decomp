/* GetShaderParam__15AglMaterialBaseUi -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns one shader parameter word, or the shared null parameter when the material has no parameter table.
 */

typedef struct AglMaterialBase {
    char pad_00[0x8C];
    unsigned int *shaderData; /* 0x8C */
} AglMaterialBase;

extern unsigned int _15AglMaterialBase$s_nullShaderParam;

unsigned int GetShaderParam__15AglMaterialBaseUi(AglMaterialBase *self, unsigned int index)
{
    unsigned int *param;

    if (self->shaderData)
        param = &self->shaderData[index];
    else
        param = &_15AglMaterialBase$s_nullShaderParam;
    return *param;
}
