/* func_0015FE10 -- 132 bytes.
 *
 * A function of the boot executable at 0x0015FE10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates count elements of the given size from a heap and clears them. When
 * the product does not fit in 32 bits, the largest size is asked for instead,
 * so that the allocation fails.
 */

extern void *func_0015F2A8(void *heap, unsigned int size);
extern void *func_001848AC(void *dest, int value, unsigned int size);

void *func_0015FE10(void *heap, unsigned int count, unsigned int size)
{
    unsigned int total = 0;
    void *block;

    if (count != 0) {
        total = count * size;
        if (((count | size) & 0xFFFF0000) && total / count != size) total = 0xFFFFFFFF;
    }
    block = func_0015F2A8(heap, total);
    if (block) func_001848AC(block, 0, total);
    return block;
}
