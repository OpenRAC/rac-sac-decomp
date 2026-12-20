/* GENPAR_QwarkBlasterSmokeRingRefreshConfig__FP34GENPAR_QwarkBlasterSmokeRingConfigUi -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the derived fields of a smoke-ring config record: reciprocal and
 * difference terms, the packed low 24 bits of the word at 0x0C, and two
 * fixed-point-scaled differences.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_04_1FE018.c.
 */

typedef struct {
    float f00;
    float f04;
    float f08;
    unsigned int i0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    unsigned int i20;
    float f24;
    float f28;
} GENPAR_QwarkBlasterSmokeRingConfig;

void GENPAR_QwarkBlasterSmokeRingRefreshConfig__FP34GENPAR_QwarkBlasterSmokeRingConfigUi(GENPAR_QwarkBlasterSmokeRingConfig *self, unsigned int n)
{
    unsigned int v = self->i0C;
    unsigned int b = (v >> 24) & 0xFF;

    self->f18 = 1.0f / self->f00;
    self->f1C = self->f04 - self->f08;
    self->i20 = v & 0xFFFFFF;
    self->f24 = (float)b;
    self->f28 = (self->f14 - self->f10) * 0x1p-31f;
}
