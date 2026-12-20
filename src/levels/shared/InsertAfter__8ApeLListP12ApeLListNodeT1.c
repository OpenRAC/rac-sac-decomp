/* InsertAfter__8ApeLListP12ApeLListNodeT1 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links a node into the list right after an existing node, or prepends it
 * when no existing node is given.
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

extern void Prepend__8ApeLListP12ApeLListNode(struct ApeLList *self, struct ApeLListNode *node);

void InsertAfter__8ApeLListP12ApeLListNodeT1(struct ApeLList *self, struct ApeLListNode *node,
                                             struct ApeLListNode *after)
{
    if (after) {
        node->previous = after;
        node->next = after->next;
        if (!after->next)
            self->last = node;
        else
            after->next->previous = node;
        after->next = node;
        ++self->count;
    } else {
        Prepend__8ApeLListP12ApeLListNode(self, node);
    }
}
