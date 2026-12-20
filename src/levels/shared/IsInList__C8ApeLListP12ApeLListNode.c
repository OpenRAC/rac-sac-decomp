/* IsInList__C8ApeLListP12ApeLListNode -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the list from its head and reports whether the given node is linked in it.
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

int IsInList__C8ApeLListP12ApeLListNode(const struct ApeLList *self, struct ApeLListNode *node)
{
    struct ApeLListNode *cur;

    for (cur = self->first; cur; cur = cur->next) {
        if (cur == node)
            return 1;
    }
    return 0;
}
