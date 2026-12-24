/* SetShaderParam__15AglMaterialBaseUif -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores a float shader parameter at the given index, allocating the
 * parameter block on first use.
 */

struct AglMaterialBase {
    char pad_00[0x8C];                  /* 0x00 */
    float *params_8C;                   /* 0x8C shader parameter block */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);

void SetShaderParam__15AglMaterialBaseUif(struct AglMaterialBase *self, unsigned int index, float value)
{
    if (self->params_8C == 0) {
        self->params_8C = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 0x10);
    }
    self->params_8C[index] = value;
}
