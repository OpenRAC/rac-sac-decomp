/* func_0013E1A0 -- 156 bytes.
 *
 * A function of the boot executable at 0x0013E1A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes a value to func_001411D8 for every channel of a group and of all its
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
extern int func_001411D8(void *channel, float value, int unk);

int func_0013E1A0(Group *self, float value)
{
    Node *node;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013E1A0((Group *)node, value);
        }
    }
    for (node = self->channels.next; node != &self->channels; node = node->next) {
        func_001411D8(node->data, value, 1);
    }
    return 0;
}
