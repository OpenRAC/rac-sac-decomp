/* Reset__8ApeLList -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the list.
 */

typedef struct ApeLListNode ApeLListNode;

typedef struct ApeLList {
    ApeLListNode *first;            /* 0x00 */
    ApeLListNode *last;             /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

void Reset__8ApeLList(ApeLList *self)
{
    self->last = 0;
    self->first = 0;
    self->count = 0;
}
