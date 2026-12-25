/* Optimize__11ApeFreeList -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the chunks that hold no used block, after taking their blocks out of the
 * list of free ones; chunks whose second user word has its lowest bit set are
 * kept.  The unit also holds the function that destroys the global table of free
 * lists at exit.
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

typedef struct ApeArrayBase {
    void *items;                            /* 0x00 */
    unsigned short count;                   /* 0x04 */
} ApeArrayBase;

extern ApeArrayBase D_FE_00226FC0;
extern void Destroy__12ApeArrayBase(ApeArrayBase *self);
extern unsigned int GetUserData__C15ApeFreeListNodeUi(const ApeLListNode *node, unsigned int index);
extern ApeLListNode *ApePtrAdd__H1Z15ApeFreeListNode_PX01Ui_PX01(ApeLListNode *node, unsigned int size);
extern void Remove__8ApeLListP12ApeLListNode(ApeLList *self, ApeLListNode *node);

/* A walk over a list that allows the current node to be removed. */
static __inline__ ApeLListNode *GetFirst(ApeLListNode **iter, const ApeLList *list)
{
    *iter = list->head;
    return *iter;
}

static __inline__ ApeLListNode *GetNext(ApeLListNode **iter)
{
    *iter = (*iter)->next;
    return *iter;
}

void Optimize__11ApeFreeList(ApeFreeList *self)
{
    ApeLListNode *chunkIter;
    ApeLListNode *chunk;
    ApeLListNode *nextChunk = GetFirst(&chunkIter, &self->chunks);

    while ((chunk = nextChunk) != 0) {
        nextChunk = GetNext(&chunkIter);

        if (!(GetUserData__C15ApeFreeListNodeUi(chunk, 1) & 1)) {
            ApeLListNode *end = ApePtrAdd__H1Z15ApeFreeListNode_PX01Ui_PX01(
                chunk, GetUserData__C15ApeFreeListNodeUi(chunk, 0));
            ApeLListNode *node;

            for (node = self->used.head; node != 0; node = node->next) {
                if (node >= chunk && node < end) break;
            }
            if (node == 0) {
                ApeLListNode *iter;
                ApeLListNode *next;
                ApeAllocator *allocator;

                next = GetFirst(&iter, &self->free);
                while ((node = next) != 0) {
                    next = GetNext(&iter);

                    if (node >= chunk && node < end) {
                        Remove__8ApeLListP12ApeLListNode(&self->free, node);
                    }
                }
                Remove__8ApeLListP12ApeLListNode(&self->chunks, chunk);
                allocator = self->allocator;
                allocator->vtbl[3].func((char *)allocator + allocator->vtbl[3].delta, chunk, 0);
            }
        }
    }
}

void D_FE_0009A690(void)
{
    Destroy__12ApeArrayBase(&D_FE_00226FC0);
}
