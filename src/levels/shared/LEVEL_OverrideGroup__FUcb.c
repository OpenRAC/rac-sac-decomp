/* LEVEL_OverrideGroup__FUcb -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forces one group of the level on or off by moving its bit between the two
 * override masks.
 */

extern unsigned long long D_L01_0024D438;
extern unsigned long long D_L01_0024D440;

void LEVEL_OverrideGroup__FUcb(unsigned char group, int on)
{
    unsigned long long mask = 1LL << group;

    if (on) {
        D_L01_0024D440 |= mask;
        D_L01_0024D438 &= ~mask;
    } else {
        D_L01_0024D438 |= mask;
        D_L01_0024D440 &= ~mask;
    }
}
