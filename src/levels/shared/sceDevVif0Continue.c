/* sceDevVif0Continue -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When VIF0 is stalled, writes the stall-cancel bit to the VIF0 FBRST
 * register and returns 1; otherwise returns 0.
 */

#define VIF0_FBRST ((volatile unsigned int *)0x10003810)

extern int func_FE_0C8CC8(void);

int sceDevVif0Continue(void)
{
    if (func_FE_0C8CC8() == 1) {
        *VIF0_FBRST = 8;
        return 1;
    }
    return 0;
}
