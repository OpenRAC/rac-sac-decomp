/* SetFogEnable__15AglMaterialBaseb -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets or clears the fog-enable bit in the material state flags.
 */

typedef struct AglMaterialBase {
    char pad_00[0x50];
    unsigned long long flags; /* 0x50 */
} AglMaterialBase;

void SetFogEnable__15AglMaterialBaseb(AglMaterialBase *self, int enable)
{
    self->flags = (self->flags & ~(1ULL << 33)) | ((unsigned long long)(enable & 1) << 33);
}
