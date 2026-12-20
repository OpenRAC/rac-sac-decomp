/* GENPAR_FireBaseRefreshConfig__FP21GENPAR_FireBaseConfigUi -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the derived fields of a config record: two differences of
 * fixed-point pairs scaled by 2^-31, the low 24 bits of the packed word at
 * 0x14, and the top byte of that word converted to a float.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_04_1FE018.c.
 */

struct GENPAR_FireBaseConfig {
    float f00;                  /* 0x00 */
    float f04;                  /* 0x04 */
    float f08;                  /* 0x08 */
    float f0C;                  /* 0x0C */
    char pad_10[4];
    unsigned int packed14;      /* 0x14 */
    char pad_18[4];
    float f1C;                  /* 0x1C */
    float f20;                  /* 0x20 */
    unsigned int low24;         /* 0x24 */
    float f28;                  /* 0x28 */
};

void GENPAR_FireBaseRefreshConfig__FP21GENPAR_FireBaseConfigUi(struct GENPAR_FireBaseConfig *self, unsigned int unused)
{
    unsigned int v;
    unsigned int b;
    float d1;
    float d0;

    v = self->packed14;
    d1 = (self->f04 - self->f00) * 0x1p-31f;
    d0 = (self->f0C - self->f08) * 0x1p-31f;
    b = (v >> 24) & 0xFF;
    self->low24 = v & 0xFFFFFF;
    self->f1C = d1;
    self->f20 = d0;
    self->f28 = (float)b;
}
