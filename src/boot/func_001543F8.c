/* func_001543F8 -- 636 bytes.
 *
 * A function of the boot executable at 0x001543F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Updates the sound groups. Groups of kind 1 with sounds in use stay in the
 * list at 0x930, all others move to the list at 0x93C. When a group stays, goes
 * through the channels: the ones above the limit of their group get the target
 * level 0, the others 1. The level of a channel moves towards its target by the
 * elapsed milliseconds divided by the fade time of the group in seconds, and the
 * volume of the channel is set again. Returns 0.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Group {
    Node node;
    char pad_0C[0x1C];
    int limit;
    int kind;
    int count;
    float fadeTime;
} Group;
typedef struct Sound {
    char pad_000[0x110];
    Group *group;
} Sound;
typedef struct Real {
    char pad_00[0x14];
    Sound *sound;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x2C];
    float level;
    float targetLevel;
    char pad_A8[0x24];
    float volume;
} Channel;
typedef struct System {
    char pad_000[0x4E0];
    Node channels;
    char pad_4EC[0x444];
    Node activeGroups;
    Node idleGroups;
} System;

extern void *D_001B7E8C;
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0014E628(Group *group, int *total);
extern int func_00140FC0(Channel *channel, float volume, int update);

static __inline__ void RemoveNode(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
}

static __inline__ void AddAfter(Node *node, Node *head)
{
    node->next = head->next;
    node->prev = head;
    node->next->prev = node;
    node->prev->next = node;
}

int func_001543F8(System *self, int elapsed)
{
    int active = 0;
    Group *group;
    Node *node, *next;
    func_0014A258(D_001B7E8C);
    group = (Group *)self->activeGroups.next;
    while (&group->node != &self->activeGroups) {
        Group *following;
        int used = 0;
        group->count = 0;
        following = (Group *)group->node.next;
        if (group->kind == 1) func_0014E628(group, &used);
        if (used) {
            active = 1;
        } else {
            RemoveNode(&group->node);
            AddAfter(&group->node, &self->idleGroups);
        }
        group = following;
    }
    func_0014A2C0(D_001B7E8C);
    if (!active) return 0;
    for (node = self->channels.next; node != &self->channels; node = next) {
        Channel *channel = node->data;
        next = node->next;
        if (!channel->reals[0] || !channel->reals[0]->sound) continue;
        group = channel->reals[0]->sound->group;
        if (!group) continue;
        if (group->kind == 1 && group->limit >= 0) {
            group->count++;
            if (group->count > group->limit) channel->targetLevel = 0.0f;
            else channel->targetLevel = 1.0f;
        }
        if (channel->level != channel->targetLevel) {
            if (group->fadeTime < 0.001f) {
                channel->level = channel->targetLevel;
            } else {
                if (channel->level < channel->targetLevel) {
                    channel->level += (float)elapsed / (group->fadeTime * 1000.0f);
                    if (channel->level > channel->targetLevel) channel->level = channel->targetLevel;
                }
                if (channel->level > channel->targetLevel) {
                    channel->level -= (float)elapsed / (group->fadeTime * 1000.0f);
                    if (channel->level < channel->targetLevel) channel->level = channel->targetLevel;
                }
            }
            func_00140FC0(channel, channel->volume, 0);
        }
    }
    return 0;
}
