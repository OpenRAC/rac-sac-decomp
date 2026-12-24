/* func_0013DF08 -- 180 bytes.
 *
 * A function of the boot executable at 0x0013DF08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Mutes a group or lifts the mute: stores the setting when asked to, passes it
 * on to all subgroups, which do not store it, and sets the mute state of every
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
    char pad_34[0x28];
    int mute;
} Group;
typedef struct Channel {
    char pad_00[0x78];
    int flags;
} Channel;
extern int func_00141B40(Channel *channel, int mute);

int func_0013DF08(Group *self, int mute, int store)
{
    Node *node;
    if (store) self->mute = mute;
    if (self->groups) {
        for (node = self->groups->node.next; node != &self->groups->node; node = node->next) {
            func_0013DF08((Group *)node, mute, 0);
        }
    }
    for (node = self->channels.next; node != &self->channels; node = node->next) {
        Channel *channel = node->data;
        func_00141B40(channel, (channel->flags >> 1) & 1);
    }
    return 0;
}
