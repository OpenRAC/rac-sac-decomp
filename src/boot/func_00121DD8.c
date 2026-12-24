/* func_00121DD8 -- 176 bytes.
 *
 * A function of the boot executable at 0x00121DD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates one block for the given size, rounded up to 32 bytes, plus all
 * queued sub-allocations. On success it stores the address of each sub-
 * allocation through its queued result pointer. Clears the queue and returns
 * the block, or 0 when the allocation fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/popmalloc.c.
 */

extern unsigned int D_001B67C0;
extern unsigned int D_001B67C4;
extern unsigned int **D_001B67C8;
extern unsigned int *D_001B67CC;
extern void *func_00121EB0(unsigned int n);

void *func_00121DD8(unsigned int bytes)
{
    void *ptr;
    unsigned int t;
    unsigned int i;

    bytes = (bytes + 31) & ~31;
    ptr = func_00121EB0(D_001B67C0 + bytes);
    D_001B67C0 = 0;
    if (ptr != 0) {
        t = (unsigned int)ptr + bytes;
        for (i = 0; i < D_001B67C4; i++) {
            *D_001B67C8[i] = t;
            t += D_001B67CC[i];
        }
    }
    D_001B67C4 = 0;
    return ptr;
}
