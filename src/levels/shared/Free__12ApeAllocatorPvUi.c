/* Free__12ApeAllocatorPvUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a block to the default memory pool.
 * The second function destroys the default allocator, a local static of
 * GetDefaultAllocator, at program exit.
 */

typedef struct ApeAllocator {
    const void *vtable;             /* 0x00 */
} ApeAllocator;

extern char _vt$12ApeAllocator[];
extern ApeAllocator D_FE_00226FF0;
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

void Free__12ApeAllocatorPvUi(ApeAllocator *self, void *block, unsigned int size)
{
    _Free__6ApeMemPv10ApeMemPool(block, 0);
}

void func_FE_09E128(void)
{
    D_FE_00226FF0.vtable = _vt$12ApeAllocator;
}
