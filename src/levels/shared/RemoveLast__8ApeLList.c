/* RemoveLast__8ApeLList -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks and returns the tail node of the list, or null when it is empty.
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

struct ApeLListNode *RemoveLast__8ApeLList(struct ApeLList *self)
{
    struct ApeLListNode *node;

    if (!self->first)
        return 0;
    node = self->last;
    Remove__8ApeLListP12ApeLListNode(self, node);
    return node;
}
