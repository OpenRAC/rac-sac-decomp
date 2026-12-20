/* GENPAR_HoverCarDustRefreshConfig__FP25GENPAR_HoverCarDustConfigUi -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives scaled differences between paired input values and unpacks a
 * 24-bit field and a top byte (as a float) from a packed word.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_04_1FE018.c.
 */

typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    unsigned int u18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float d2C;
    float d30;
    float d34;
    unsigned int u38;
    float f3C;
    float d40;
    float d44;
} Cfg;

void GENPAR_HoverCarDustRefreshConfig__FP25GENPAR_HoverCarDustConfigUi(Cfg *self, unsigned int unused)
{
    unsigned int v = self->u18;
    unsigned int b = (v >> 24) & 0xFF;

    self->d2C = (self->f04 - self->f00) * 0x1p-31f;
    self->d30 = (self->f0C - self->f08) * 0x1p-31f;
    self->d34 = self->f10 - self->f14;
    self->u38 = v & 0xFFFFFF;
    self->f3C = (float)b;
    self->d40 = (self->f20 - self->f1C) * 0x1p-31f;
    self->d44 = (self->f28 - self->f24) * 0x1p-31f;
}
