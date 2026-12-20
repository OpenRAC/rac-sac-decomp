/* Alloc__18ApeBucketAllocatorUibUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a block from the bucket heap and, when requested and the size
 * is non-zero, clears the block before returning it.
 */

extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern void *memset(void *dst, int value, unsigned int count);

void *Alloc__18ApeBucketAllocatorUibUi(void *self, unsigned int size, int zero,
                                       unsigned int unused_a3)
{
    void *block;

    block = BucketAlloc__6ApeMemUi(size);
    if (zero != 0) {
        if (size != 0)
            memset(block, 0, size);
    }
    return block;
}
