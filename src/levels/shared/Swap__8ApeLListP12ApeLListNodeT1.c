/* Swap__8ApeLListP12ApeLListNodeT1 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Exchanges the positions of two nodes of a linked list: both are unlinked,
 * then the second node is re-inserted after the old predecessor of the first
 * node and the first node is re-inserted after the second.
 */

struct ApeLListNode {
    struct ApeLListNode *next;      /* 0x0 */
    struct ApeLListNode *previous;  /* 0x4 */
};

struct ApeLList {
    struct ApeLListNode *first;     /* 0x0 */
    struct ApeLListNode *last;      /* 0x4 */
    unsigned int count;             /* 0x8 */
};

extern void Remove__8ApeLListP12ApeLListNode(struct ApeLList *self, struct ApeLListNode *node);
extern void InsertAfter__8ApeLListP12ApeLListNodeT1(struct ApeLList *self, struct ApeLListNode *node,
                                                    struct ApeLListNode *after);

void Swap__8ApeLListP12ApeLListNodeT1(struct ApeLList *self, struct ApeLListNode *a,
                                      struct ApeLListNode *b)
{
    struct ApeLListNode *prev = a->previous;

    Remove__8ApeLListP12ApeLListNode(self, a);
    Remove__8ApeLListP12ApeLListNode(self, b);
    InsertAfter__8ApeLListP12ApeLListNodeT1(self, b, prev);
    InsertAfter__8ApeLListP12ApeLListNodeT1(self, a, b);
}
