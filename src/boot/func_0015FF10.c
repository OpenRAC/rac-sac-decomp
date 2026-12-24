/* func_0015FF10 -- 32 bytes.
 *
 * A function of the boot executable at 0x0015FF10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates several blocks, each with its own size, from a heap: passes its
 * arguments and the options 0 on to func_0015EF50 and returns its result.
 */

extern void **func_0015EF50(void *heap, unsigned int count, unsigned int *sizes, int options, void **blocks);

void **func_0015FF10(void *heap, unsigned int count, unsigned int *sizes, void **blocks)
{
    return func_0015EF50(heap, count, sizes, 0, blocks);
}
