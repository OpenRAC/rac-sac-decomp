/* func_00178210 -- 104 bytes.
 *
 * A function of the boot executable at 0x00178210; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stops the first vector interface: mode 0 breaks it off at once, mode 1 stops
 * it at the end of the current command, and any other mode does nothing.
 * Returns 0 when the interface was idle or already stopped, else 1.
 */

#define VIF0_FBRST (*(volatile unsigned int *)0x10003810)

extern int func_001782E8(void);

int func_00178210(int mode)
{
    int state;

    if ((state = func_001782E8()) == 0 || state == 1)
        return 0;
    if (mode == 0)
        VIF0_FBRST = 2;
    else if (mode == 1)
        VIF0_FBRST = 4;
    return 1;
}
