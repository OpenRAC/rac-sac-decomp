/* func_001420F0 -- 1068 bytes.
 *
 * A function of the boot executable at 0x001420F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a channel to another group, or to the main group of the system when
 * none is given: takes it out of the list of the old group, puts it into the
 * list of the new one and keeps the two counts. When asked to, it then tells
 * every real voice about the change and applies mute, pause, volume, pan or
 * levels and frequency again. Returns 36 when the channel has no voice, or the
 * error code of the mute or pause step.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Group {
    char pad_00[0x28];
    Node channels;
    int channelCount;
} Group;
typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Real {
    char pad_00[0x1C];
    unsigned int mode;
    char pad_20[0x20];
    float maxFrequency;
    float minFrequency;
    char pad_48[0x4];
    Method *methods;
} Real;
typedef struct System {
    char pad_000[0x504];
    int inputCount;
    int outputCount;
    char pad_50C[0x3B4];
    Group *mainGroup;
} System;
typedef struct Channel {
    char pad_00[0x2C];
    System *system;
    int realCount;
    Real *reals[16];
    unsigned int handle;
    int flags;
    int panMode;
    char pad_80[0x8];
    int unk_88;
    char pad_8C[0x4];
    Group *group;
    Node groupNode;
    char pad_A0[0x2C];
    float volume;
    float frequency;
    float pan;
    float speakers[8];
    char pad_F8[0x40];
    float *levels;
} Channel;
typedef int (*GroupCall)(void *self, Group *oldGroup, Group *newGroup, int arg3);
typedef int (*FloatCall)(void *self, float value);
extern int func_001404C8(Channel *self, int search);
extern int func_00140E58(Channel *self, int paused);
extern int func_00140FC0(Channel *self, float volume, int update);
extern int func_001411D8(Channel *self, float pan, int update);
extern int func_001414B0(Channel *self, float a, float b, float c, float d, float e, float f, float g, float h, int update);
extern int func_00141708(Channel *self, int row, float *levels, int count, int update);
extern int func_00141B40(Channel *self, int muted);

static __inline__ int IsEmpty(Node *node)
{
    return node->next == node && node->prev == node;
}

static __inline__ void Remove(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
}

static __inline__ void AddAfter(Node *node, Node *head, void *data)
{
    node->next = head->next;
    node->prev = head;
    node->next->prev = node;
    node->prev->next = node;
    node->data = data;
}

static __inline__ int GetLevels(Channel *self, int output, float *levels, int count)
{
    int i;
    if (!levels || !count) return 37;
    if (output < 0 || output >= self->system->outputCount) return 37;
    if (!self->reals[0]) return 36;
    if (self->levels) {
        for (i = 0; i < count; i++) levels[i] = self->levels[self->system->inputCount * output + i];
    } else {
        for (i = 0; i < count; i++) levels[i] = 0.0f;
    }
    return 0;
}

static __inline__ int SetFrequency(Channel *self, float frequency)
{
    int i;
    float previous = self->frequency;
    if (!self->reals[0]) return 36;
    if (frequency < self->reals[0]->minFrequency) frequency = self->reals[0]->minFrequency;
    if (frequency > self->reals[0]->maxFrequency) frequency = self->reals[0]->maxFrequency;
    self->frequency = frequency;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        ((FloatCall)real->methods[16].call)((char *)real + real->methods[16].delta, self->frequency);
    }
    if (self->unk_88) {
        if ((previous < 0.0f && self->frequency > 0.0f) || (previous > 0.0f && self->frequency < 0.0f)) {
            func_001404C8(self, 1);
        }
    }
    return 0;
}

static __inline__ int IsPaused(Channel *self)
{
    if (self->flags & 1) return 1;
    return 0;
}

int func_001420F0(Channel *self, Group *group, int update, int arg3)
{
    float levels[2][16];
    Group *oldGroup = self->group;
    int result;
    int i;
    if (oldGroup) {
        if (IsEmpty(&self->groupNode)) return 0;
        oldGroup->channelCount--;
        Remove(&self->groupNode);
    }
    if (!group) group = self->system->mainGroup;
    self->group = group;
    AddAfter(&self->groupNode, &group->channels, self);
    self->group->channelCount++;
    if (!self->reals[0]) return 36;
    if (update) {
        if (self->panMode == 2) {
            for (i = 0; i < self->system->outputCount; i++) GetLevels(self, i, levels[i], self->system->inputCount);
        }
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            ((GroupCall)real->methods[3].call)((char *)real + real->methods[3].delta, oldGroup, self->group, arg3);
        }
        result = func_00141B40(self, (self->flags & 2) != 0);
        if (result) return result;
        result = func_00140E58(self, IsPaused(self));
        if (result) return result;
        func_00140FC0(self, self->volume, 0);
        if (!(self->reals[0]->mode & 0x10)) {
            if (self->panMode == 0) {
                func_001411D8(self, self->pan, 1);
            } else if (self->panMode == 1) {
                func_001414B0(self, self->speakers[0], self->speakers[1], self->speakers[2], self->speakers[3],
                              self->speakers[4], self->speakers[5], self->speakers[6], self->speakers[7], 1);
            } else if (self->panMode == 2) {
                for (i = 0; i < self->system->outputCount; i++) func_00141708(self, i, levels[i], self->system->inputCount, 1);
            }
        }
        SetFrequency(self, self->frequency);
    }
    return 0;
}
