/* func_0013E240 -- 164 bytes.
 *
 * A function of the boot executable at 0x0013E240; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes a pointer to func_00144CC8 for every channel of a group and of all its
 * subgroups. Returns 37 without a pointer.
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
extern int func_00144CC8(void *channel, void *values);

int func_0013E240(Group *self, void *values)
{
    Node *node;
    if (!values) return 37;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013E240((Group *)node, values);
        }
    }
    for (node = self->channels.next; node != &self->channels; node = node->next) {
        func_00144CC8(node->data, values);
    }
    return 0;
}
