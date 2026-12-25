/* sceDevVif0GetErr -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the VIF0 error register.
 */

#define VIF0_ERR ((volatile unsigned int *)0x10003820)

unsigned int sceDevVif0GetErr(void)
{
    return *VIF0_ERR;
}
