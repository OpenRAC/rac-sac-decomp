/* func_001781E8 -- 36 bytes.
 *
 * A function of the boot executable at 0x001781E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Resets the first vector interface and masks two of its error reports.
 */

#define VIF0_FBRST (*(volatile unsigned int *)0x10003810)
#define VIF0_ERR (*(volatile unsigned int *)0x10003820)

void func_001781E8(void)
{
    VIF0_FBRST = 1;
    VIF0_ERR = 6;
}
