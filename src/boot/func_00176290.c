/* func_00176290 -- 136 bytes.
 *
 * Waits until the graphics path is idle: the DMA channels of both vector
 * interfaces, the first vector interface itself, vector unit 1 and the graphics
 * interface. Returns 0. The retail code uses neither argument.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/00131A08.c (GPL-3.0).
 */

#define D1_CHCR (*(volatile unsigned int *)0x10009000)
#define D2_CHCR (*(volatile unsigned int *)0x1000A000)
#define VIF1_STAT (*(volatile unsigned int *)0x10003C00)
#define GIF_STAT (*(volatile unsigned int *)0x10003020)
#define CHANNEL_RUNS 0x100
#define VECTOR_UNIT_1_RUNS 0x100

/* Reads the status register of vector unit 0, which shows what both units do. */
static __inline__ unsigned int EeVectorStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("cfc2.ni %0,$vi29" : "=r"(r));
    return r;
}

int func_00176290(int mode, int timeout)
{
    int busy;

    do {
        busy = 0;
        if (D1_CHCR & CHANNEL_RUNS) {
            busy = 1;
        }
        if (D2_CHCR & CHANNEL_RUNS) {
            busy |= 2;
        }
        if (VIF1_STAT & 3) {
            busy |= 4;
        }
        if (EeVectorStatus() & VECTOR_UNIT_1_RUNS) {
            busy |= 8;
        }
        if (GIF_STAT & 0xC00) {
            busy |= 0x10;
        }
    } while (busy != 0);
    return 0;
}
