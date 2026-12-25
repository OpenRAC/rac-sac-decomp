/* AddChunk__11ApeFreeListUi -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates one more chunk for a free list, records its size and its flag in the chunk
 * header, and puts every element of the chunk on the list of free elements.
 */

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

typedef struct ApeAllocator {
    const VMethod *vtbl;                    /* 0x00 */
} ApeAllocator;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    ApeAllocator *allocator;                /* 0x24 */
    unsigned int elementSize;               /* 0x28 */
    unsigned int field_2C;                  /* 0x2C */
    unsigned short growCount;               /* 0x30 */
} ApeFreeList;

extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern unsigned int GetChunkAllocSize__C11ApeFreeList(const ApeFreeList *self);
extern void SetUserData__15ApeFreeListNodeUiUi(void *node, unsigned int value, unsigned int index);
extern void Append__8ApeLListP12ApeLListNode(ApeLList *self, void *node);
extern void Prepend__8ApeLListP12ApeLListNode(ApeLList *self, void *node);
extern unsigned int GetOffset__15ApeFreeListNode(void);

static __inline__ void *Allocate(ApeAllocator *allocator, unsigned int size, int pool, int alignment)
{
    return ((void *(*)(void *, unsigned int, int, int))allocator->vtbl[1].func)(
        (char *)allocator + allocator->vtbl[1].delta, size, pool, alignment);
}

void AddChunk__11ApeFreeListUi(ApeFreeList *self, unsigned int fixed)
{
    unsigned int i;
    unsigned int elementSize = ApeAlign__H1ZUi_X01Ui_X01(self->elementSize, 16);
    unsigned int chunkSize = GetChunkAllocSize__C11ApeFreeList(self);
    void *chunk = Allocate(self->allocator, chunkSize + 16, 0, 16);
    char *node;

    SetUserData__15ApeFreeListNodeUiUi(chunk, chunkSize, 0);
    SetUserData__15ApeFreeListNodeUiUi(chunk, fixed, 1);
    Append__8ApeLListP12ApeLListNode(&self->blocks, chunk);
    node = (char *)chunk + GetOffset__15ApeFreeListNode();
    for (i = 0; i < self->growCount; i++) {
        Prepend__8ApeLListP12ApeLListNode(&self->free, node);
        node = node + GetOffset__15ApeFreeListNode() + elementSize;
    }
}
