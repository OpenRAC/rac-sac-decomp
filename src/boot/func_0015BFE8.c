/* func_0015BFE8 -- 72 bytes.
 *
 * A function of the boot executable at 0x0015BFE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the nodes of the list at offset 0x160 and stores the number through
 * count. Returns 0, or 37 without a place for the number.
 */

typedef struct Node {
    struct Node *next;      /* 0x00 */
    struct Node *prev;      /* 0x04 */
    void *data;             /* 0x08 */
} Node;

typedef struct System {
    char pad_000[0x160];
    Node list;              /* 0x160 */
} System;

int func_0015BFE8(System *self, int *count)
{
    Node *node;
    int total;

    if (!count) return 37;
    total = 0;
    for (node = self->list.next; node != &self->list; node = node->next) total++;
    *count = total;
    return 0;
}
