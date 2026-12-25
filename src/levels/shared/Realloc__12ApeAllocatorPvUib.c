/* Realloc__12ApeAllocatorPvUib -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resizes a block of the first memory pool. The clear flag is not used.
 */

extern void *_Resize__6ApeMemPvUi10ApeMemPool(void *block, unsigned int size, int pool);

void *Realloc__12ApeAllocatorPvUib(void *self, void *block, unsigned int size, int clear)
{
    return _Resize__6ApeMemPvUi10ApeMemPool(block, size, 0);
}
