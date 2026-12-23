/* sceDevVif0Pause -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the VIF0 status is neither 0 nor 1, writes the stop bit chosen by the
 * mode to the VIF0 FBRST register and returns 1; otherwise returns 0.
 */

extern int func_FE_0C8CC8(void);

int sceDevVif0Pause(int mode)
{
    int stat = func_FE_0C8CC8();

    if (stat == 0) {
        return 0;
    }
    if (stat == 1) {
        return 0;
    }
    if (mode == 0) {
        *(volatile unsigned int *)0x10003810 = 2;
    } else if (mode == 1) {
        *(volatile unsigned int *)0x10003810 = 4;
    }
    return 1;
}
