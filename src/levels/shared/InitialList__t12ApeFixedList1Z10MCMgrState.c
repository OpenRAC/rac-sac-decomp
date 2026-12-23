/* InitialList__t12ApeFixedList1Z10MCMgrState -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a fixed list: chains every node into the free list and marks the used
 * list as empty.
 */

typedef struct ListNode {
    int previous;                   /* 0x00 */
    int next;                       /* 0x04 */
    int value;                      /* 0x08 */
    unsigned int isFree : 1;        /* 0x0C */
    unsigned int id : 16;
} ListNode;

typedef struct ApeFixedList {
    int freeHead;                   /* 0x00 */
    int freeTail;                   /* 0x04 */
    int usedHead;                   /* 0x08 */
    int usedTail;                   /* 0x0C */
    int usedCount;                  /* 0x10 */
    int freeCount;                  /* 0x14 */
    int capacity;                   /* 0x18 */
    ListNode *nodes;                /* 0x1C */
} ApeFixedList;

void InitialList__t12ApeFixedList1Z10MCMgrState(ApeFixedList *self)
{
    int i;

    for (i = 0; i < self->capacity; i++) {
        self->nodes[i].previous = i - 1;
        self->nodes[i].next = i + 1;
        self->nodes[i].isFree = 1;
        self->nodes[i].id = 0;
    }
    self->nodes[0].previous = -1;
    self->nodes[self->capacity - 1].next = -1;
    self->usedHead = -1;
    self->usedTail = -1;
    self->freeHead = 0;
    self->freeTail = self->capacity - 1;
    self->usedCount = 0;
    self->freeCount = self->capacity;
}
