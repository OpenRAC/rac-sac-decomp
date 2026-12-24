/* func_0016D888 -- 92 bytes.
 *
 * A function of the boot executable at 0x0016D888; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gets the handle of the entry with the given position in the circular list at
 * offset 0x234 of the object. Returns 0, or 37 without a place for the result
 * or when the list has no such entry.
 */

typedef struct Node {
    struct Node *next;          /* 0x00 */
    char pad_04[0x14];
    unsigned int handle;        /* 0x18 */
} Node;

typedef struct Factory {
    char pad_000[0x234];
    Node list;                  /* 0x234 */
} Factory;

static __inline__ Node *GetNodeAt(Node *head, int index)
{
    Node *node = head->next;

    if (node == head) return 0;
    for (; index > 0; index--) {
        node = node->next;
        if (node == head) return 0;
    }
    return node;
}

int func_0016D888(Factory *self, int index, unsigned int *handle)
{
    Node *node;

    if (!handle) return 37;
    node = GetNodeAt(&self->list, index);
    if (node) {
        *handle = node->handle;
        return 0;
    }
    return 37;
}
