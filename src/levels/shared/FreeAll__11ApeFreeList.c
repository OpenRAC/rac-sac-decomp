/* FreeAll__11ApeFreeList -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every node of the free list's first embedded list onto its second
 * embedded list, one node at a time, until the first list is empty.
 */

struct ApeLListNode;

extern void *RemoveFirst__8ApeLList(void *list);
extern void Prepend__8ApeLListP12ApeLListNode(void *list, void *node);

/* struct ApeFreeList: 0x00 = list head, 0x0C = second list. */
struct ApeFreeList {
    struct ApeLListNode *head;              /* 0x00 */
    unsigned char pad_04[0x08];             /* 0x04 */
};

void FreeAll__11ApeFreeList(struct ApeFreeList *self)
{
    while (self->head != 0) {
        void *node = RemoveFirst__8ApeLList(self);

        Prepend__8ApeLListP12ApeLListNode((char *)self + 0x0C, node);
    }
}
