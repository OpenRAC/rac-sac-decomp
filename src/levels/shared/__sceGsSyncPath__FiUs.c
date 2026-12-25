/* __sceGsSyncPath__FiUs -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits until the graphics path is idle: the DMA channels of both vector
 * interfaces, the first vector interface itself, vector unit 1 and the graphics
 * interface. Returns 0.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/00131A08.c (GPL-3.0).
 */

/* Reads the status register of vector unit 0, which shows what both units do. */
static __inline__ unsigned int EeVectorStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("cfc2.ni %0,$vi29" : "=r"(r));
    return r;
}

int __sceGsSyncPath__FiUs(void)
{
    int busy;

    do {
        busy = 0;
        if ((*(volatile unsigned int *)0x10009000) & 0x100) {
            busy = 1;
        }
        if ((*(volatile unsigned int *)0x1000A000) & 0x100) {
            busy |= 2;
        }
        if ((*(volatile unsigned int *)0x10003C00) & 3) {
            busy |= 4;
        }
        if (EeVectorStatus() & 0x100) {
            busy |= 8;
        }
        if ((*(volatile unsigned int *)0x10003020) & 0xC00) {
            busy |= 0x10;
        }
    } while (busy != 0);
    return 0;
}
