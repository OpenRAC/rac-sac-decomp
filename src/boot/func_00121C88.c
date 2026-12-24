/* func_00121C88 -- 336 bytes.
 *
 * A function of the boot executable at 0x00121C88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Queues one sub-allocation: rounds the size up to 32 bytes, adds padding that
 * staggers the start of the next block by one cache line, adds the size to the
 * running total and stores the result address and size in two parallel tables.
 * When the tables are full it allocates tables twice as large, copies both and
 * frees the old ones unless they are the initial static tables. Returns
 * nothing.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/pushmalloc.c.
 */

extern unsigned int D_001B67C0;
extern unsigned int D_001B67C4;
extern unsigned int **D_001B67C8;
extern unsigned int *D_001B67CC;
extern unsigned int D_001B67D0;
extern void *func_00121EB0(unsigned int);
extern void func_00121F68(void *);
extern void func_001270B0(void *, const void *, unsigned int);

void func_00121C88(void *result, unsigned int bytes)
{
    if (D_001B67D0 == D_001B67C4) {
        unsigned int **results = func_00121EB0(D_001B67D0 * 16);
        unsigned int *sizes = (unsigned int *)(results + D_001B67D0 * 2);

        func_001270B0(results, D_001B67C8, D_001B67D0 * sizeof(*results));
        func_001270B0(sizes, D_001B67CC, D_001B67D0 * sizeof(*sizes));
        D_001B67D0 *= 2;
        if (D_001B67D0 != 64)
            func_00121F68(D_001B67C8);
        D_001B67C8 = results;
        D_001B67CC = sizes;
    }

    bytes = (bytes + 31) & ~31u;
    bytes += ((((D_001B67C0 >> 5) & 31)
              - ((bytes >> 5) & 31) + 33) & 31) << 5;
    D_001B67C0 += bytes;
    D_001B67CC[D_001B67C4] = bytes;
    D_001B67C8[D_001B67C4++] = result;
}
