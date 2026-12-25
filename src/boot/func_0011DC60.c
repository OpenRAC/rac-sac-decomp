/* func_0011DC60 -- 76 bytes.
 *
 * A function of the boot executable at 0x0011DC60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the numbers of the sound tracks that the next opened movie plays, at
 * most eight of them.
 */

extern unsigned int D_001B2D40;
extern int D_001B2D48[8];

void func_0011DC60(unsigned int count, const int *tracks)
{
    unsigned int i;

    if (count > 8)
        count = 8;
    D_001B2D40 = count;
    for (i = 0; i < count; i++)
        D_001B2D48[i] = tracks[i];
}
