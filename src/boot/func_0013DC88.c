/* func_0013DC88 -- 184 bytes.
 *
 * A function of the boot executable at 0x0013DC88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Brings the effective pitch of a group up to date: its own pitch times the
 * one of the parent group. Then does the same for all subgroups and sets the
 * current value of every channel of the group again.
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
    char pad_34[0x20];
    float pitch;
    float realPitch;
} Group;
extern int func_00144028(void *channel, float value);
extern int func_00144158(void *channel, float *out);

int func_0013DC88(Group *self)
{
    Node *node, *link;
    float value;
    float pitch = self->pitch;
    self->realPitch = self->parent ? self->parent->realPitch * pitch : pitch;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013DC88((Group *)node);
        }
    }
    for (link = self->channels.next; link != &self->channels; link = link->next) {
        void *channel = link->data;
        func_00144158(channel, &value);
        func_00144028(channel, value);
    }
    return 0;
}
