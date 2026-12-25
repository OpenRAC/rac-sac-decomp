/* func_001784B8 -- 92 bytes.
 *
 * A function of the boot executable at 0x001784B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes quadwords to the input queue of the first vector interface until all
 * are sent or bit 28 of its status register is set. Returns the number of
 * quadwords written.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

#define VIF0_STAT (*(volatile unsigned int *)0x10003800)

#define VIF0_FIFO (*(volatile u128 *)0x10004000)

int func_001784B8(const u128 *data, int count)
{
    int i;

    for (i = 0; count-- != 0; i++) {
        if (VIF0_STAT & 0x10000000)
            return i;
        VIF0_FIFO = *data++;
    }
    return i;
}
