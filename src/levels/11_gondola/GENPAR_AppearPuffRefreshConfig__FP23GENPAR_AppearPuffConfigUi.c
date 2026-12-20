/* GENPAR_AppearPuffRefreshConfig__FP23GENPAR_AppearPuffConfigUi -- 180 bytes.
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
    char pad_24[4];
    float d28;
    float d2C;
    float d30;
    unsigned int u34;
    float f38;
    float d3C;
} Cfg;

void GENPAR_AppearPuffRefreshConfig__FP23GENPAR_AppearPuffConfigUi(Cfg *self, unsigned int unused)
{
    unsigned int v = self->u18;
    unsigned int b = (v >> 24) & 0xFF;

    self->d28 = (self->f04 - self->f00) * 0x1p-31f;
    self->d2C = (self->f0C - self->f08) * 0x1p-31f;
    self->d30 = self->f10 - self->f14;
    self->u34 = v & 0xFFFFFF;
    self->f38 = (float)b;
    self->d3C = (self->f20 - self->f1C) * 0x1p-31f;
}
