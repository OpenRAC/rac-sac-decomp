/* LEVEL1.REL 0x058FF0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x058FF0 (52 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned int group, int hidden)
{
    unsigned int bit = 1U << (group & 31);

    if (hidden != 0) {
        *mask &= ~bit;
        return;
    }
    *mask |= bit;
}
