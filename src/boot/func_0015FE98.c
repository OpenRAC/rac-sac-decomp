/* func_0015FE98 -- 48 bytes.
 *
 * A function of the boot executable at 0x0015FE98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Changes the size of a block of a heap with func_0015EB40. Without a block, a
 * new one is allocated.
 */

extern void *func_0015EB40(void *heap, void *block, unsigned int size);
extern void *func_0015F2A8(void *heap, unsigned int size);

void *func_0015FE98(void *heap, void *block, unsigned int size)
{
    if (!block) return func_0015F2A8(heap, size);
    return func_0015EB40(heap, block, size);
}
