/* SetLightEnable__15AglMaterialBaseb -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the lighting-enable flag in bit 32 of the material's 64-bit
 * render-state word at offset 0x50.
 */

typedef struct AglMaterialBase {
    char pad_00[0x50];
    unsigned long long low : 32;        /* 0x50 */
    unsigned long long lightEnable : 1; /* 0x54 bit 0 */
    unsigned long long unk : 1;
    unsigned long long visibility : 1;  /* 0x54 bit 2 */
} AglMaterialBase;

void SetLightEnable__15AglMaterialBaseb(AglMaterialBase *self, unsigned char enable)
{
    self->lightEnable = enable;
}
