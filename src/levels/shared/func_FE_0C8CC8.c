/* func_FE_0C8CC8 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports how the first VIF is busy: 0 when its packet pipeline is idle, otherwise a code for the
 * stage it is held in, from 1 when a stall or interrupt is pending to 4 when only the pipeline runs.
 */

#define VIF0_STAT ((volatile unsigned int *)0x10003800)

int func_FE_0C8CC8(void)
{
    unsigned int stat = *VIF0_STAT;

    if ((stat & 0x3) == 0) {
        return 0;
    }
    if (stat & 0x700) {
        return 1;
    }
    if (stat & 0xC) {
        return 2;
    }
    if (stat & 0x3000) {
        return 3;
    }
    return 4;
}
