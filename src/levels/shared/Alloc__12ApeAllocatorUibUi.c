/* Alloc__12ApeAllocatorUibUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a block of the requested size from the memory pool and, when
 * requested and the size is non-zero, clears the block before returning it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Alloc__18ApeBucketAllocatorUibUi.c.
 */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int flags);
extern void *memset(void *dst, int value, unsigned int count);

void *Alloc__12ApeAllocatorUibUi(void *self, unsigned int size, int zero, int flags)
{
    void *block;

    block = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, flags);
    if (zero != 0) {
        if (size != 0)
            memset(block, 0, size);
    }
    return block;
}
