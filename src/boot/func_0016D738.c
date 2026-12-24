/* func_0016D738 -- 72 bytes.
 *
 * A function of the boot executable at 0x0016D738; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the entries of the circular list at offset 0x160 of the object.
 * Returns 37 without a place for the result, otherwise 0.
 */

typedef struct Node {
    struct Node *next;
} Node;

int func_0016D738(char *self, int *count)
{
    Node *head, *node;
    int n;
    if (!count) return 37;
    head = (Node *)(self + 0x160);
    n = 0;
    for (node = head->next; node != head; node = node->next) n++;
    *count = n;
    return 0;
}
