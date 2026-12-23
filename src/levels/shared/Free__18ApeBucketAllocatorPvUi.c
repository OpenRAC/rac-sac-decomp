/* Free__18ApeBucketAllocatorPvUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a block to the memory bucket of its size.
 * The second function destroys the default allocator, a local static of
 * GetDefaultAllocator, at program exit.
 */

typedef struct ApeAllocator {
    const void *vtable;             /* 0x00 */
} ApeAllocator;

extern char _vt$12ApeAllocator[];
extern ApeAllocator D_FE_00226FF8;
extern void BucketFree__6ApeMemPvUi(void *block, unsigned int size);

void Free__18ApeBucketAllocatorPvUi(ApeAllocator *self, void *block, unsigned int size)
{
    BucketFree__6ApeMemPvUi(block, size);
}

void func_FE_09E268(void)
{
    D_FE_00226FF8.vtable = _vt$12ApeAllocator;
}
