/* func_0016AAD8 -- 68 bytes.
 *
 * A function of the boot executable at 0x0016AAD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the entries of a circular list and those among them that are in use.
 * Each result is optional. Returns 0.
 */

typedef struct Node {
    struct Node *next;
    char pad_04[0x20];
    int used;
} Node;

int func_0016AAD8(Node *head, int *count, int *usedCount)
{
    Node *node;
    int all = 0, used = 0;
    for (node = head->next; node != head; node = node->next) {
        if (node->used) used++;
        all++;
    }
    if (count) *count = all;
    if (usedCount) *usedCount = used;
    return 0;
}
