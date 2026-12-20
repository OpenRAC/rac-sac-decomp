/* IsValid__8ApeLList -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the list's consistency: the forward walk from the head and the
 * backward walk from the tail must both visit exactly count nodes.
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

int IsValid__8ApeLList(const struct ApeLList *self)
{
    struct ApeLListNode *cur;
    unsigned int n;

    n = 0;
    cur = self->first;
    while (cur) {
        cur = cur->next;
        n++;
    }
    if (n != self->count) {
        return 0;
    }

    n = 0;
    cur = self->last;
    while (cur) {
        cur = cur->previous;
        n++;
    }
    return n == self->count;
}
