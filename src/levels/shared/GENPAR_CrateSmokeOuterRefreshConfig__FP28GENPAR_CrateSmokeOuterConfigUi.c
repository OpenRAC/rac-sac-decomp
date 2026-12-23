/* GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes scaled deltas, a clamped inverse factor and the packed colour
 * split into a 24-bit value and an alpha float.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_1E6CC0.c.
 */

typedef struct {
    float f_00, f_04, f_08, f_0C, f_10, f_14;  /* 0x00 */
    unsigned packed;                            /* 0x18 */
    float f_1C, f_20;                           /* 0x1C */
    char pad_24[0x28 - 0x24];
    float o_28, o_2C, o_30, o_34;               /* 0x28 */
    unsigned o_38;                              /* 0x38 */
    float o_3C, o_40;                           /* 0x3C */
} GENPAR_CrateSmokeOuterConfig;

void GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi(GENPAR_CrateSmokeOuterConfig *self, unsigned int texture)
{
    float t;

    (void)texture;
    self->o_28 = 1.0f / self->f_00;
    self->o_2C = (self->f_08 - self->f_04) * 4.656612873077393e-10f;
    self->o_30 = self->f_10 - self->f_14;
    if (self->f_0C > 0.99f)
        t = 100.0f;
    else
        t = 1.0f / (1.0f - self->f_0C);
    self->o_34 = t;
    self->o_38 = self->packed & 0xFFFFFF;
    self->o_3C = (float)((self->packed >> 24) & 0xFF);
    self->o_40 = (self->f_20 - self->f_1C) * 4.656612873077393e-10f;
}
