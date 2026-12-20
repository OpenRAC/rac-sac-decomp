/* GENPAR_TorpedoAirRefreshConfig__FP23GENPAR_TorpedoAirConfigUi -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns three 0x20-fixed-point differences into floats scaled by 2^-31,
 * splits the word at 0x14 into its low 24 bits and its top byte, and writes
 * that top byte back as a float.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_04_1FE018.c.
 */

typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
    char pad0[4];
    int i14;
    float f18;
    float f1C;
    float f20;
    float f24;
    int i28;
    float f2C;
    float f30;
} TorpedoAirRec;

void GENPAR_TorpedoAirRefreshConfig__FP23GENPAR_TorpedoAirConfigUi(TorpedoAirRec *a0, unsigned int unused)
{
    unsigned int v = a0->i14;
    unsigned int b = (v >> 24) & 0xFF;

    a0->f20 = (a0->f04 - a0->f00) * 0x1p-31f;
    a0->f24 = (a0->f0C - a0->f08) * 0x1p-31f;
    a0->i28 = v & 0xFFFFFF;
    a0->f2C = (float)b;
    a0->f30 = (a0->f1C - a0->f18) * 0x1p-31f;
}
