/* func_001782D8 -- 16 bytes.
 *
 * A function of the boot executable at 0x001782D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the error mask register of the first vector interface.
 */

#define VIF0_ERR (*(volatile unsigned int *)0x10003820)

int func_001782D8(void)
{
    return VIF0_ERR;
}
