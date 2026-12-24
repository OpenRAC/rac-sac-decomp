/* func_00154A18 -- 440 bytes.
 *
 * A function of the boot executable at 0x00154A18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares a channel with one voice of the second output and stores it through
 * the last argument. The index -2 reuses the channel already there, -1 takes a
 * free channel or stops the last one of the sorted list, any other value names
 * a channel. The third argument is not used. Returns 0 or an error code: 37
 * without a place for the result, 10 when no channel is left.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Node Node;
struct Node {
    Node *next;
    Node *prev;
    void *data;
    unsigned int priority;
};
typedef struct Output {
    char pad_00[0x18];
    Method *methods;            /* 0x18 */
} Output;
typedef struct Real {
    char pad_00[0x20];
    unsigned int flags;         /* 0x20 */
} Real;
typedef struct Channel {
    Node node;                  /* 0x00 */
    Node sortNode;              /* 0x10 */
    int index;                  /* 0x20 */
    char pad_24[0xC];
    int realCount;              /* 0x30 */
    Real *reals[16];            /* 0x34 */
    unsigned int handle;        /* 0x74 */
    unsigned int flags;         /* 0x78 */
    char pad_7C[0x144];
} Channel;                      /* 0x1C0 */
typedef struct System {
    char pad_000[0x158];
    Channel *channels;          /* 0x158 */
    char pad_15C[4];
    Node usedChannels;          /* 0x160 */
    char pad_170[0x1B0];
    Node freeChannels;          /* 0x320 */
    char pad_330[0x1B0];
    Node sortedChannels;        /* 0x4E0 */
    char pad_4F0[0x20];
    Output *secondOutput;       /* 0x510 */
} System;

extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_001409D0(Channel *self, int mode);
extern int func_00143F60(Channel *self);

static __inline__ int IsEmpty(Node *head)
{
    return head->next == head && head->prev == head;
}

static __inline__ Node *GetPrevious(Node *node)
{
    return node->prev;
}

static __inline__ void RemoveNode(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
}

static __inline__ void AddBefore(Node *node, Node *head)
{
    node->prev = head->prev;
    node->next = head;
    head->prev = node;
    node->prev->next = node;
}

int func_00154A18(System *self, int index, void *unused, Channel **out)
{
    Real *reals[16];
    Channel *channel;
    Output *output;
    int result;

    func_001848AC(reals, 0, sizeof(reals));
    if (!out) return 37;
    if (index == -2) {
        channel = *out;
        if (!channel) index = -1;
        else if (channel->reals[0]->flags & 0x80) index = channel->index;
        else func_001409D0(channel, 0x10);
    }
    if (index != -2) {
        *out = 0;
        if (index != -1) {
            channel = &self->channels[index];
            func_00143F60(channel);
        } else if (!IsEmpty(&self->freeChannels)) {
            channel = (Channel *)self->freeChannels.next;
        } else {
            Node *last = GetPrevious(&self->sortedChannels);
            if (IsEmpty(&self->sortedChannels)) return 10;
            channel = (Channel *)last->data;
            func_001409D0(channel, 0x15);
        }
        RemoveNode(&channel->node);
        AddBefore(&channel->node, &self->usedChannels);
    }
    output = self->secondOutput;
    result = output->methods[2].call((char *)output + output->methods[2].delta, 0x40, reals, 1, 1, 0, 0);
    if (result) return result;
    channel->reals[0] = reals[0];
    channel->realCount = 1;
    *out = channel;
    return 0;
}
