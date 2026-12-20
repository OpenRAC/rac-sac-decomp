/* GENPAR_FlameWallFireRefreshConfig__FP26GENPAR_FlameWallFireConfigUi -- 200 bytes.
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
    char pad_1C[4];
    float f20;
    float f24;
    float f28;
    float f2C;
    char pad_30[4];
    float d34;
    float d38;
    float d3C;
    unsigned int u40;
    float f44;
    float d48;
    float d4C;
} Cfg;

void GENPAR_FlameWallFireRefreshConfig__FP26GENPAR_FlameWallFireConfigUi(Cfg *self, unsigned int unused)
{
    unsigned int v = self->u18;
    unsigned int b = (v >> 24) & 0xFF;

    self->d34 = (self->f04 - self->f00) * 0x1p-31f;
    self->d38 = (self->f0C - self->f08) * 0x1p-31f;
    self->d3C = self->f10 - self->f14;
    self->u40 = v & 0xFFFFFF;
    self->f44 = (float)b;
    self->d48 = (self->f24 - self->f20) * 0x1p-31f;
    self->d4C = (self->f2C - self->f28) * 0x1p-31f;
}
