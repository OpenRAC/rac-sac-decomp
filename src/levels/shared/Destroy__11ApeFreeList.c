/* Destroy__11ApeFreeList -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks every node of the three lists, gives the chunks back to the allocator
 * and takes the free list out of the global table.  In the first loop the node
 * just read from the head is compared with the head again.
 */

typedef struct ApeLListNode {
    struct ApeLListNode *next;              /* 0x00 */
    struct ApeLListNode *previous;          /* 0x04 */
} ApeLListNode;

typedef struct ApeLList {
    ApeLListNode *head;                     /* 0x00 */
    ApeLListNode *tail;                     /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeAllocator {
    const VMethod *vtbl;                    /* 0x00 */
} ApeAllocator;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList chunks;                        /* 0x18 */
    ApeAllocator *allocator;                /* 0x24 */
} ApeFreeList;

typedef struct ApeFreeListArray {
    ApeFreeList **items;                    /* 0x00 */
    unsigned short count;                   /* 0x04 */
} ApeFreeListArray;

extern ApeFreeListArray *GetFLList__14ApeFreeListMgr(void);
extern void Delete__t9ApeTArray1ZP11ApeFreeListi(ApeFreeListArray *self, int index);
extern void Remove__8ApeLListP12ApeLListNode(ApeLList *self, ApeLListNode *node);

static __inline__ ApeFreeList **At(ApeFreeListArray *array, int index)
{
    return &array->items[index];
}

void Destroy__11ApeFreeList(ApeFreeList *self)
{
    if (self->allocator != 0) {
        ApeLListNode *node;
        ApeFreeListArray *lists;
        int i;

        node = self->used.head;
        while (node != 0) {
            if (node == self->used.head) Remove__8ApeLListP12ApeLListNode(&self->used, node);
            node = self->used.head;
        }
        while ((node = self->free.head) != 0) {
            Remove__8ApeLListP12ApeLListNode(&self->free, node);
        }
        for (node = self->chunks.head; node != 0; node = self->chunks.head) {
            ApeAllocator *allocator;

            Remove__8ApeLListP12ApeLListNode(&self->chunks, node);
            allocator = self->allocator;
            allocator->vtbl[3].func((char *)allocator + allocator->vtbl[3].delta, node, 0);
        }
        self->allocator = 0;
        lists = GetFLList__14ApeFreeListMgr();
        i = lists->count;
        while (--i != -1) {
            if (*At(lists, i) == self) {
                Delete__t9ApeTArray1ZP11ApeFreeListi(lists, i);
                break;
            }
        }
    }
}
