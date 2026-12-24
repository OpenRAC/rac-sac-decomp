/* func_0015FEC8 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015FEC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its three arguments on to func_0015ED10, which allocates size bytes at
 * a multiple of alignment, and returns the block.
 */

extern void *func_0015ED10(void *heap, unsigned int alignment, unsigned int size);

void *func_0015FEC8(void *heap, unsigned int alignment, unsigned int size)
{
    return func_0015ED10(heap, alignment, size);
}
