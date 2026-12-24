/* func_0013D360 -- 252 bytes.
 *
 * A function of the boot executable at 0x0013D360; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Brings two effective levels of a group up to date: one minus its own value,
 * times the level of the parent group. Then does the same for all subgroups
 * and sets the two current values of every channel of the group again.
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
    char pad_34[0x10];
    float unk_44;
    float unk_48;
    float real_4C;
    float real_50;
} Group;
extern int func_001448C8(void *channel, float a, float b, int unk);
extern int func_001449E8(void *channel, float *a, float *b);

int func_0013D360(Group *self)
{
    Node *node, *link;
    float level = 1.0f - self->unk_44;
    float direct;
    self->real_4C = self->parent ? self->parent->real_4C * level : level;
    direct = 1.0f - self->unk_48;
    self->real_50 = self->parent ? self->parent->real_50 * direct : direct;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013D360((Group *)node);
        }
    }
    for (link = self->channels.next; link != &self->channels; link = link->next) {
        void *channel = link->data;
        float a, b;
        func_001449E8(channel, &a, &b);
        func_001448C8(channel, a, b, 0);
    }
    return 0;
}
