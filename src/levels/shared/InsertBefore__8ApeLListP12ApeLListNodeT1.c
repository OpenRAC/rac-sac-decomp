/* InsertBefore__8ApeLListP12ApeLListNodeT1 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links a node into the list right before an existing node, or appends it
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

extern void Append__8ApeLListP12ApeLListNode(struct ApeLList *self, struct ApeLListNode *node);

void InsertBefore__8ApeLListP12ApeLListNodeT1(struct ApeLList *self, struct ApeLListNode *node,
                                              struct ApeLListNode *before)
{
    if (before) {
        node->previous = before->previous;
        node->next = before;
        if (!before->previous)
            self->first = node;
        else
            before->previous->next = node;
        before->previous = node;
        ++self->count;
    } else {
        Append__8ApeLListP12ApeLListNode(self, node);
    }
}
