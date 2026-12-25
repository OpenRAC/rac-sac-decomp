/* Create__11ApeFreeListUiUiP12ApeAllocatorb -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a free list for elements of one size: allocates the first chunk, chooses the
 * size of the later ones and registers the list with the manager.
 * The count is tested for zero a second time although it cannot be zero there.
 * The index that the append returns is not used.
 */

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    void *allocator;                        /* 0x24 */
    unsigned int elementSize;               /* 0x28 */
    unsigned int field_2C;                  /* 0x2C */
} ApeFreeList;

extern void *GetDefaultAllocator__12ApeAllocator(void);
extern void SetChunkGrowSize__11ApeFreeListUi(ApeFreeList *self, unsigned int count);
extern void AddChunk__11ApeFreeListUi(ApeFreeList *self, unsigned int fixed);
extern void *GetFLList__14ApeFreeListMgr(void);
extern int Append__t9ApeTArray1ZP11ApeFreeListRCP11ApeFreeList(void *array, ApeFreeList *const *item);

static __inline__ void Register(ApeFreeList *list)
{
    void *lists = GetFLList__14ApeFreeListMgr();
    ApeFreeList *item = list;

    Append__t9ApeTArray1ZP11ApeFreeListRCP11ApeFreeList(lists, &item);
}

void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int fixed)
{
    self->elementSize = elementSize;
    self->allocator = allocator ? allocator : GetDefaultAllocator__12ApeAllocator();
    self->field_2C = 0;
    SetChunkGrowSize__11ApeFreeListUi(self, count ? count : 1);
    if (count != 0) {
        unsigned int flag = 0;

        if (fixed) {
            flag = 1;
        }
        AddChunk__11ApeFreeListUi(self, flag);
        if (count > 16) {
            count /= 4;
            if (count < 16) {
                count = 16;
            }
        } else if (count == 0) {
            count = 16;
        }
        SetChunkGrowSize__11ApeFreeListUi(self, count);
    }
    Register(self);
}
