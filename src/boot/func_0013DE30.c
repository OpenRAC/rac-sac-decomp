/* func_0013DE30 -- 184 bytes.
 *
 * A function of the boot executable at 0x0013DE30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Pauses or resumes a group: stores the setting when asked to, passes it on to
 * all subgroups, which do not store it, and sets the pause state of every
 * channel of the group again from its own flag.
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
    char pad_34[0x2C];
    int paused;
} Group;
typedef struct Channel {
    char pad_00[0x78];
    int flags;
} Channel;
extern int func_00140E58(Channel *channel, int paused);

int func_0013DE30(Group *self, int paused, int store)
{
    Node *node;
    if (store) self->paused = paused;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013DE30((Group *)node, paused, 0);
        }
    }
    for (node = self->channels.next; node != &self->channels; node = node->next) {
        Channel *channel = node->data;
        int on = 0;
        if (channel->flags & 1) on = 1;
        func_00140E58(channel, on);
    }
    return 0;
}
