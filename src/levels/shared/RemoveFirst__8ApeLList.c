/* RemoveFirst__8ApeLList -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks and returns the head node of the list, or null when it is empty.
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

struct ApeLListNode *RemoveFirst__8ApeLList(struct ApeLList *self)
{
    struct ApeLListNode *node = self->first;

    if (!node)
        return 0;
    Remove__8ApeLListP12ApeLListNode(self, node);
    return node;
}
