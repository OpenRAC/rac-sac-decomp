/* GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives scaled deltas, a clamped reciprocal and the four colour channels of a flame effect config as floats.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_03_1FD698.c.
 */

typedef struct GENPAR_MobyFlameFireConfig {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
    float f_10;
    float f_14;
    float f_18;
    unsigned int color_1C;
    char pad_20[4];
    float f_24;
    float f_28;
    float f_2C;
    float f_30;
    float f_34;
    float f_38;
    float f_3C;
    float f_40;
    float f_44;
    float f_48;
    float f_4C;
    float f_50;
    float f_54;
    float f_58;
} GENPAR_MobyFlameFireConfig;

void GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(GENPAR_MobyFlameFireConfig *self, unsigned int flags)
{
    self->f_34 = (self->f_04 - self->f_00) * 4.656612873077393e-10f;
    self->f_38 = (self->f_0C - self->f_08) * 4.656612873077393e-10f;
    self->f_3C = self->f_14 - self->f_18;
    self->f_40 = (self->f_10 > 0.9900000095367432f) ? 100.0f : 1.0f / (1.0f - self->f_10);
    self->f_44 = (float)(self->color_1C & 0xFF);
    self->f_48 = (float)((self->color_1C >> 8) & 0xFF);
    self->f_4C = (float)((self->color_1C >> 16) & 0xFF);
    self->f_50 = (float)((self->color_1C >> 24) & 0xFF);
    self->f_54 = (self->f_28 - self->f_24) * 4.656612873077393e-10f;
    self->f_58 = (self->f_30 - self->f_2C) * 4.656612873077393e-10f;
}
