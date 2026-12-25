/* func_00176388 -- 108 bytes.
 *
 * A function of the boot executable at 0x00176388; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks through the first 512 KB of kernel memory for the entry that func_00176540
 * installed, the kernel address of the code at 0x001764E0, with four equal words that
 * are not zero in front of it, and puts that word back in its place.
 */

extern char D_001764E0[];

void func_00176388(void)
{
    unsigned int address;

    for (address = 0x80000000; address != 0x80080000; address += 4) {
        unsigned int *entry = (unsigned int *)address;

        if (entry[0] == ((unsigned int)D_001764E0 | 0x80000000) && entry[-1] != 0 && entry[-1] == entry[-2] &&
            entry[-1] == entry[-3] && entry[-1] == entry[-4]) {
            entry[0] = entry[-1];
            return;
        }
    }
}
