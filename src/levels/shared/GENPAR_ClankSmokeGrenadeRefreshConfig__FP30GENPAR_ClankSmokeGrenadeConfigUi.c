/* GENPAR_ClankSmokeGrenadeRefreshConfig__FP30GENPAR_ClankSmokeGrenadeConfigUi -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives scaled float deltas, the low 24 bits and a float of the top byte
 * of a packed field.
 *
 * Adapted from rac5-sm-decomp src/levels/07_dreamtime/LEVEL_07_1F6CC8.c.
 */

typedef struct {
    float f_00, f_04, f_08, f_0C, f_10, f_14;  /* 0x00 */
    unsigned packed;                            /* 0x18 */
    float f_1C, f_20, f_24, f_28;               /* 0x1C */
    char pad_2C[0x34 - 0x2C];
    float o_34, o_38, o_3C;                     /* 0x34 */
    unsigned o_40;                              /* 0x40 */
    float o_44, o_48, o_4C;                     /* 0x44 */
} GENPAR_ClankSmokeGrenadeConfig;

void GENPAR_ClankSmokeGrenadeRefreshConfig__FP30GENPAR_ClankSmokeGrenadeConfigUi(GENPAR_ClankSmokeGrenadeConfig *self, unsigned int texture)
{
    unsigned int n;
    unsigned int c;

    (void)texture;
    self->o_34 = (self->f_04 - self->f_00) * 4.656612873077393e-10f;
    self->o_38 = (self->f_0C - self->f_08) * 4.656612873077393e-10f;
    self->o_3C = self->f_10 - self->f_14;
    n = self->packed;
    self->o_40 = n & 0xFFFFFF;
    c = (n >> 24) & 0xFF;
    self->o_44 = (float)c;
    self->o_48 = (self->f_20 - self->f_1C) * 4.656612873077393e-10f;
    self->o_4C = (self->f_28 - self->f_24) * 4.656612873077393e-10f;
}
