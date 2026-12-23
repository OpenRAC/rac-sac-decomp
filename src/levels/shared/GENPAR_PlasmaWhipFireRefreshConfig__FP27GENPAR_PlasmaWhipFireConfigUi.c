/* GENPAR_PlasmaWhipFireRefreshConfig__FP27GENPAR_PlasmaWhipFireConfigUi -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives scaled deltas, a clamped reciprocal and the four colour channels
 * of a plasma whip fire configuration as floats.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_03_1FD698.c.
 */

typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
    float f_10;
    char pad_14[4];
    unsigned int color_18;      /* 0x18 */
    float f_1C;
    float f_20;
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
} GENPAR_PlasmaWhipFireConfig;

void GENPAR_PlasmaWhipFireRefreshConfig__FP27GENPAR_PlasmaWhipFireConfigUi(GENPAR_PlasmaWhipFireConfig *self, unsigned int flags)
{
    self->f_30 = (self->f_04 - self->f_00) * 4.656612873077393e-10f;
    self->f_34 = (self->f_0C - self->f_08) * 4.656612873077393e-10f;
    self->f_38 = (self->f_10 > 0.9900000095367432f) ? 100.0f : 1.0f / (1.0f - self->f_10);
    self->f_3C = (float)(self->color_18 & 0xFF);
    self->f_40 = (float)((self->color_18 >> 8) & 0xFF);
    self->f_44 = (float)((self->color_18 >> 16) & 0xFF);
    self->f_48 = (float)((self->color_18 >> 24) & 0xFF);
    self->f_4C = (self->f_24 - self->f_20) * 4.656612873077393e-10f;
    self->f_50 = (self->f_2C - self->f_28) * 4.656612873077393e-10f;
}
