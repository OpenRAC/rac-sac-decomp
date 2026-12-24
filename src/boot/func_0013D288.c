/* func_0013D288 -- 216 bytes.
 *
 * A function of the boot executable at 0x0013D288; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Brings the effective value of a group up to date: its own value times the
 * one of the parent group. Then does the same for all subgroups and sets the
 * current value of every channel of the group again, with a flag that tells
 * whether the effective value changed.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Group {
    Node node;
    char pad_0C[0x14];
    struct Group *parent;
    struct Group *groups;
    Node channels;
    char pad_34[8];
    float volume;
    float real;
} Group;
extern int func_00140FC0(void *channel, float value, int unk);
extern int func_00143FF8(void *channel, float *out);

int func_0013D288(Group *self)
{
    Node *node, *link;
    int changed = 0;
    float real = self->volume;
    float value;
    if (self->parent) real = self->parent->real * self->volume;
    if (real != self->real) changed = 1;
    self->real = real;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013D288((Group *)node);
        }
    }
    for (link = self->channels.next; link != &self->channels; link = link->next) {
        void *channel = link->data;
        func_00143FF8(channel, &value);
        func_00140FC0(channel, value, changed);
    }
    return 0;
}
