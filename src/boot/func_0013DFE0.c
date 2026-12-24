/* func_0013DFE0 -- 136 bytes.
 *
 * A function of the boot executable at 0x0013DFE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00143F60 for every channel of a group and of all its subgroups.
 * The next channel is looked up before the call.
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
extern int func_00143F60(void *channel);

int func_0013DFE0(Group *self)
{
    Node *node;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013DFE0((Group *)node);
        }
    }
    node = self->channels.next;
    while (node != &self->channels) {
        void *channel = node->data;
        node = node->next;
        func_00143F60(channel);
    }
    return 0;
}
