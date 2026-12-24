/* func_0015C840 -- 124 bytes.
 *
 * A function of the boot executable at 0x0015C840; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Walks the circular list at offset 0x160 of the object and calls
 * func_00143F60 for every entry for which func_001450A8 gives the value
 * passed in. Returns 0.
 */

typedef struct Node {
    struct Node *next;
} Node;

typedef struct System {
    char pad_000[0x160];
    Node entries;
} System;

extern int func_001450A8(Node *self, int *value);
extern int func_00143F60(Node *self);

int func_0015C840(System *self, int value)
{
    Node *node = self->entries.next;

    while (node != &self->entries) {
        Node *next = node->next;
        int current;

        func_001450A8(node, &current);
        if (current == value) func_00143F60(node);
        node = next;
    }
    return 0;
}
