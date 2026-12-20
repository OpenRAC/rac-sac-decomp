/* sceDevVif0PutFifo -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies quadwords into the VIF0 FIFO until the count runs out or the VIF0
 * status reports the FIFO direction bit; returns how many were written.
 */

typedef unsigned int u_long128 __attribute__((mode(TI)));

#define VIF0_STAT ((volatile unsigned int *)0x10003800)
#define VIF0_FIFO ((u_long128 *)0x10004000)

int sceDevVif0PutFifo(u_long128 *addr, int n)
{
    int i = 0;

    while (n--) {
        if (*VIF0_STAT & 0x10000000)
            return i;
        *VIF0_FIFO = *addr;
        i++;
        addr++;
    }
    return i;
}
