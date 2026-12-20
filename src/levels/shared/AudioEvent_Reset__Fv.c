/* AudioEvent_Reset__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the global audio event word, then the flag byte of each of the
 * thirty-two 0x20-byte audio event records.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0744A0.c.
 */

extern int D_L01_00279720;
extern char D_L01_003B37B8[];

void AudioEvent_Reset__Fv(void)
{
    unsigned int i;

    D_L01_00279720 = 0;
    for (i = 0; i < 0x20; i++) {
        D_L01_003B37B8[0x1E + i * 0x20] = 0;
    }
}
