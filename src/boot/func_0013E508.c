/* func_0013E508 -- 128 bytes.
 *
 * A function of the boot executable at 0x0013E508; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives a subgroup of a group by its number. Returns 37 when the group has no
 * list, the number is out of range or there is no place for the result.
 */

typedef struct Node {
    struct Node *next;
} Node;
typedef struct Group {
    char pad_00[0x24];
    Node *groups;
} Group;

static __inline__ int CountNodes(Node *head)
{
    Node *node;
    int count = 0;
    for (node = head->next; node != head; node = node->next) count++;
    return count;
}

int func_0013E508(Group *self, int index, Node **out)
{
    Node *node;
    int count, i;
    if (!self->groups || (count = CountNodes(self->groups), index < 0) || index >= count || !out) return 37;
    node = self->groups->next;
    for (i = 0; i < count; i++) {
        if (i == index) *out = node;
        node = node->next;
    }
    return 0;
}
