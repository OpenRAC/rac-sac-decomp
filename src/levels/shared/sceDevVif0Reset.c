/* sceDevVif0Reset -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets VIF0 through its FBRST register, then masks its DMA tag-mismatch
 * and undefined-code errors in the error register.
 */

#define VIF0_FBRST ((volatile unsigned int *)0x10003810)
#define VIF0_ERR ((volatile unsigned int *)0x10003820)

void sceDevVif0Reset(void)
{
    *VIF0_FBRST = 1;
    *VIF0_ERR = 6;
}
