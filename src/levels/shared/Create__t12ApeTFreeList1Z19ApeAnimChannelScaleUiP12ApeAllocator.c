/* Allocate a free list for this object type. */

struct ApeFreeList;
struct ApeAllocator;

extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(
    struct ApeFreeList *self, unsigned int elementSize, unsigned int count,
    struct ApeAllocator *allocator, int clear);

void Create__t12ApeTFreeList1Z19ApeAnimChannelScaleUiP12ApeAllocator(
    struct ApeFreeList *self, unsigned int count, struct ApeAllocator *allocator)
{
    Create__11ApeFreeListUiUiP12ApeAllocatorb(self, 0x60, count, allocator, 0);
}
