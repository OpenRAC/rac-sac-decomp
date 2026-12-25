/* func_00178278 -- 60 bytes.
 *
 * A function of the boot executable at 0x00178278; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Lets the first vector interface go on after a stop. Returns 1 when it was
 * stopped, else 0.
 */

#define VIF0_FBRST (*(volatile unsigned int *)0x10003810)

extern int func_001782E8(void);

int func_00178278(void)
{
    if (func_001782E8() != 1)
        return 0;
    VIF0_FBRST = 8;
    return 1;
}
