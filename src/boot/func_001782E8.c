/* func_001782E8 -- 80 bytes.
 *
 * A function of the boot executable at 0x001782E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the state of the first vector interface: 0 idle, 1 stopped, 2 waiting
 * for the vector unit, 3 stopped by an error, 4 running.
 */

#define VIF0_STAT (*(volatile unsigned int *)0x10003800)

int func_001782E8(void)
{
    unsigned int status = VIF0_STAT;

    if ((status & 3) == 0)
        return 0;
    if (status & 0x700)
        return 1;
    if (status & 0xC)
        return 2;
    if (status & 0x3000)
        return 3;
    return 4;
}
