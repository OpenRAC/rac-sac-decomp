/* GENPAR_HoverCarJetRefreshConfig__FP24GENPAR_HoverCarJetConfigUi -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives scaled differences between paired input values and unpacks a
 * 24-bit field and a top byte (as a float) from a packed word.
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
    float d24;
    float d28;
    float d2C;
    unsigned int u30;
    float f34;
    float d38;
} Cfg;

void GENPAR_HoverCarJetRefreshConfig__FP24GENPAR_HoverCarJetConfigUi(Cfg *self, unsigned int unused)
{
    unsigned int v = self->u18;
    unsigned int b = (v >> 24) & 0xFF;

    self->d24 = (self->f04 - self->f00) * 0x1p-31f;
    self->d28 = (self->f0C - self->f08) * 0x1p-31f;
    self->d2C = self->f10 - self->f14;
    self->u30 = v & 0xFFFFFF;
    self->f34 = (float)b;
    self->d38 = (self->f20 - self->f1C) * 0x1p-31f;
}
