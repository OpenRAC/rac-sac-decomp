/* Expand__t12ApeFixedList1Z10MCMgrStatei -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Grows the list to a new capacity: moves the nodes to a larger block and
 * chains the added ones onto the end of the free list.
 */

typedef unsigned int u32;

typedef struct {
    int previous;                /* 0x00 */
    int next;                    /* 0x04 */
    int item;                    /* 0x08 */
    unsigned int isFree : 1;     /* 0x0C */
    unsigned int generation : 16;
    unsigned int unk_bits : 15;
} ListNode;

typedef struct {
    int freeHead;                /* 0x00 */
    int freeTail;                /* 0x04 */
    char pad_08[0xC];
    int freeCount;               /* 0x14 */
    int capacity;                /* 0x18 */
    ListNode *nodes;             /* 0x1C */
} ApeFixedList;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memcpy(void *dst, const void *src, u32 size);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void Expand__t12ApeFixedList1Z10MCMgrStatei(ApeFixedList *self, int capacity)
{
    ListNode *nodes;
    int i;

    if (capacity != self->capacity) {
        nodes = (ListNode *)_Alloc__6ApeMemUi10ApeMemPooli(capacity * sizeof(ListNode), 0, 16);
        memcpy(nodes, self->nodes, self->capacity * sizeof(ListNode));
        if (self->nodes != 0) {
            _Free__6ApeMemPv10ApeMemPool(self->nodes, 0);
        }
        self->nodes = nodes;
        self->nodes[self->capacity].previous = self->freeTail;
        if (self->freeCount != 0) {
            self->nodes[self->freeTail].next = self->capacity;
        }
        self->nodes[self->capacity].next = self->capacity + 1;
        for (i = self->capacity + 1; i < capacity; i++) {
            self->nodes[i].previous = i - 1;
            self->nodes[i].next = i + 1;
            self->nodes[i].isFree = 1;
            self->nodes[i].generation = 0;
        }
        self->nodes[capacity - 1].next = -1;
        if (self->freeCount == 0) {
            self->freeHead = self->capacity;
        }
        self->freeTail = capacity - 1;
        self->freeCount += capacity - self->capacity;
        self->capacity = capacity;
    }
}
