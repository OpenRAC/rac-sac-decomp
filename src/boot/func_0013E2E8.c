/* func_0013E2E8 -- 168 bytes.
 *
 * A function of the boot executable at 0x0013E2E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes two pointers to func_00141C68 for every channel of a group and of all its
 * subgroups.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Group {
    Node node;
    char pad_0C[0x18];
    struct Group *groups;
    Node channels;
} Group;
extern int func_00141C68(void *channel, void *a, void *b);

int func_0013E2E8(Group *self, void *a, void *b)
{
    Node *node;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013E2E8((Group *)node, a, b);
        }
    }
    for (node = self->channels.next; node != &self->channels; node = node->next) {
        func_00141C68(node->data, a, b);
    }
    return 0;
}
