/* Alloc__11ApeFreeList -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the first block from the free list (adding a chunk when it is
 * empty), clears it, moves it to the used list and returns its offset
 * address, keeping the running maximum in the list's size field.
 */

typedef struct ApeLListNode ApeLListNode;
typedef struct ApeFreeList ApeFreeList;

struct ApeFreeList {
    char pad_00[8];              /* 0x00 used list */
    unsigned int m_08;           /* 0x08 */
    ApeLListNode *freeHead_0C;   /* 0x0C free list (first node) */
    char pad_10[0x1C];           /* 0x10 */
    unsigned int m_2C;           /* 0x2C */
};

extern void AddChunk__11ApeFreeListUi(ApeFreeList *self, unsigned int count);
extern void Remove__8ApeLListP12ApeLListNode(void *list, ApeLListNode *node);
extern void Prepend__8ApeLListP12ApeLListNode(void *list, ApeLListNode *node);
extern unsigned int GetAlignedBlockSize__C11ApeFreeList(const ApeFreeList *self);
extern unsigned int GetOffset__15ApeFreeListNode(void);
extern void *memset(void *dst, int c, unsigned int n);

static __inline__ unsigned int Max(unsigned int a, unsigned int b)
{
    return a > b ? a : b;
}

char *Alloc__11ApeFreeList(ApeFreeList *self)
{
    ApeLListNode *node;
    void *list;
    unsigned int size;

    list = (char *)self + 0xC;
    node = self->freeHead_0C;
    if (node == 0) {
        AddChunk__11ApeFreeListUi(self, 0);
        node = self->freeHead_0C;
    }
    Remove__8ApeLListP12ApeLListNode(list, node);
    size = GetAlignedBlockSize__C11ApeFreeList(self);
    memset(node, 0, size);
    Prepend__8ApeLListP12ApeLListNode(self, node);

    self->m_2C = Max(self->m_2C, self->m_08);
    return (char *)node + GetOffset__15ApeFreeListNode();
}
