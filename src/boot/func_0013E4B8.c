/* func_0013E4B8 -- 80 bytes.
 *
 * A function of the boot executable at 0x0013E4B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the subgroups of a group; a group without a list has none. Returns
 * 37 without a place for the result, otherwise 0.
 */

typedef struct Node {
    struct Node *next;
} Node;

typedef struct Group {
    char pad_00[0x24];
    Node *groups;
} Group;

int func_0013E4B8(Group *self, int *count)
{
    Node *head, *node;
    int n;
    if (!count) return 37;
    head = self->groups;
    if (!head) {
        *count = 0;
    } else {
        n = 0;
        for (node = head->next; node != head; node = node->next) n++;
        *count = n;
    }
    return 0;
}
