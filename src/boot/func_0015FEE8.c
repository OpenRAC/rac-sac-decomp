/* func_0015FEE8 -- 40 bytes.
 *
 * A function of the boot executable at 0x0015FEE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates several blocks of one size from a heap: passes the address of the
 * size and the options 3 on to func_0015EF50 and returns its result.
 */

extern void **func_0015EF50(void *heap, unsigned int count, unsigned int *sizes, int options, void **blocks);

void **func_0015FEE8(void *heap, unsigned int count, unsigned int size, void **blocks)
{
    unsigned int blockSize = size;

    return func_0015EF50(heap, count, &blockSize, 3, blocks);
}
