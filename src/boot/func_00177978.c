/* func_00177978 -- 20 bytes.
 *
 * A function of the boot executable at 0x00177978; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the DMA register at 0x1000E060 and returns its former value.
 */

int func_00177978(int value)
{
    int *address = (int *)0x1000E060;
    int previous = *address;

    *address = value;
    return previous;
}
