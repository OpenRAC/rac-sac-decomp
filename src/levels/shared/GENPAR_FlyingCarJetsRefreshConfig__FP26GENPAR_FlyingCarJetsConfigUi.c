/* GENPAR_FlyingCarJetsRefreshConfig__FP26GENPAR_FlyingCarJetsConfigUi -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives scaled deltas and a packed byte field from an input record.
 *
 * Adapted from rac5-sm-decomp src/levels/07_dreamtime/LEVEL_07_1F6CC8.c.
 */

void GENPAR_FlyingCarJetsRefreshConfig__FP26GENPAR_FlyingCarJetsConfigUi(unsigned int *o, unsigned int unused)
{
    float *f = (float *)o;
    unsigned int n;
    unsigned int c;

    f[12] = (f[1] - f[0]) * 4.6566128730773926e-10f;
    f[13] = (f[3] - f[2]) * 4.6566128730773926e-10f;
    n = o[5];
    o[14] = n & 0x00FFFFFFu;
    c = (n >> 24) & 0xFFu;
    f[15] = (float)c;
    f[16] = (f[8] - f[7]) * 4.6566128730773926e-10f;
    f[17] = (f[10] - f[9]) * 4.6566128730773926e-10f;
}
