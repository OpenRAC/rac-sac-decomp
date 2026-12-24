/* func_00154678 -- 928 bytes.
 *
 * A function of the boot executable at 0x00154678; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares a channel for a sound and stores it through the last argument. The
 * index -2 reuses the channel already there, -1 takes a free channel or stops
 * the last one of the sorted list, any other value names a channel. The voices
 * come from the first output, or one voice from the second output when the
 * first fails or finds another number of them. They are then written to the
 * channel, or to the voice group of the sound. Returns 0 or an error code: 37
 * for a bad argument, 10 when no channel is left.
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
typedef struct Real Real;
struct Real {
    int unk_00;
    int index;                  /* 0x04 */
    char pad_08[8];
    Output *output;             /* 0x10 */
    char pad_14[0xC];
    unsigned int flags;         /* 0x20 */
    char pad_24[0x60];
    int count;                  /* 0x84 */
    Real *items[16];            /* 0x88 */
};
typedef struct Sound Sound;
struct Sound {
    char pad_000[0x40];
    int unk_40;                 /* 0x040 */
    char pad_044[0x60];
    int partCount;              /* 0x0A4 */
    char pad_0A8[0x88];
    Method *methods;            /* 0x130 */
    char pad_134[0x10];
    Real *group;                /* 0x144 */
    Sound *part;                /* 0x148 */
};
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
    char pad_000[0x154];
    int channelCount;           /* 0x154 */
    Channel *channels;          /* 0x158 */
    char pad_15C[4];
    Node usedChannels;          /* 0x160 */
    char pad_170[0x1B0];
    Node freeChannels;          /* 0x320 */
    char pad_330[0x1B0];
    Node sortedChannels;        /* 0x4E0 */
    Output *output;             /* 0x4F0 */
    int outputType;             /* 0x4F4 */
    char pad_4F8[0x18];
    Output *secondOutput;       /* 0x510 */
} System;

extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_001409D0(Channel *self, int mode);
extern int func_00143F60(Channel *self);
extern int func_0015AB28(System *self, Sound *sound);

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

int func_00154678(System *self, int index, Sound *sound, Channel **out)
{
    Real *reals[16];
    unsigned int mode;
    int found;
    Channel *channel;
    int count;
    int result;

    func_001848AC(reals, 0, sizeof(reals));
    if (!out) return 37;
    result = sound->methods[40].call((char *)sound + sound->methods[40].delta, &mode);
    if (result) return result;
    if (mode & 0x20000) {
        result = func_0015AB28(self, sound);
        if (result) return result;
    }
    if (index == -2) {
        channel = *out;
        if (!channel) index = -1;
        else if (!channel->reals[0] || (channel->reals[0]->flags & 0x80)) index = channel->index;
        else func_001409D0(channel, 0x18);
    }
    if (index != -2) {
        *out = 0;
        if (index != -1) {
            if (index < 0 || index >= self->channelCount) return 37;
            channel = &self->channels[index];
            func_00143F60(channel);
        } else if (!IsEmpty(&self->freeChannels)) {
            channel = (Channel *)self->freeChannels.next;
        } else {
            Node *last = GetPrevious(&self->sortedChannels);
            if (IsEmpty(&self->sortedChannels)) return 10;
            channel = (Channel *)last->data;
            func_001409D0(channel, 0x1D);
        }
        RemoveNode(&channel->node);
        AddBefore(&channel->node, &self->usedChannels);
    }
    if (mode & 0x80) {
        if (sound->part) count = sound->part->partCount;
        else count = 0;
    } else {
        count = sound->partCount;
    }
    if (!count) count = 1;
    if (((mode & 0x40) || self->outputType == 8) && (mode & 0x200)) {
        result = 50;
    } else {
        Output *output = self->output;
        result = output->methods[2].call((char *)output + output->methods[2].delta, mode, reals, count, sound->unk_40, &found, 0);
    }
    if (result || found != count) {
        Output *output = self->secondOutput;
        count = 1;
        result = output->methods[2].call((char *)output + output->methods[2].delta, mode, reals, count, sound->unk_40, 0, 0);
    }
    if (result) return result;
    if (reals[0]->output == self->secondOutput) channel->flags |= 4;
    if (mode & 0x80) {
        if (reals[0]->output == self->secondOutput) {
            channel->realCount = 1;
            channel->reals[0] = reals[0];
            channel->reals[0]->index = 0;
        } else {
            Real *group = sound->group;
            int i;
            channel->realCount = 1;
            channel->reals[0] = group;
            group->count = count;
            group->index = 0;
            for (i = 0; i < count; i++) {
                Real *real = reals[i];
                group->items[i] = real;
                real->index = i;
            }
        }
    } else {
        int i;
        channel->realCount = count;
        for (i = 0; i < count; i++) {
            Real *real = reals[i];
            channel->reals[i] = real;
            real->index = i;
        }
    }
    *out = channel;
    return 0;
}
