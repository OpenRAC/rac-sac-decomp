/* func_001409D0 -- 1160 bytes.
 *
 * A function of the boot executable at 0x001409D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stops a channel; the bits of the second argument select the steps. With 0x20
 * and a value at offset 0xA8 it only marks the channel and returns. Otherwise
 * it resets the flags of the voices, calls the stop method of each, can put the
 * channel back in the list of the system, can call the end callback, detaches
 * the voices from their sound and can give the channel a new serial number.
 * Returns 0 or an error code, 36 when the channel has no voice. The game reads
 * and writes the flags of a voice again for each of the five changes, and
 * clears three flags of the channel one by one.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;
typedef struct Node Node;
struct Node {
    Node *next;
    Node *prev;
    void *data;
    unsigned int key;
};
typedef struct Sound {
    char pad_000[0x120];
    int useCount;
    char pad_124[0xC];
    Method *methods;
} Sound;
typedef struct Real {
    char pad_00[0xC];
    void *channel;
    char pad_10[4];
    Sound *sound;
    int unk_18;
    char pad_1C[4];
    unsigned int flags;
    char pad_24[0x28];
    Method *methods;
} Real;
typedef struct System {
    char pad_000[0x320];
    Node channels;
    char pad_330[0x63C];
    char pool[0x4C0];
    void *lock;
} System;
typedef struct Channel {
    Node node;
    Node sortNode;
    char pad_20[8];
    int serial;
    System *system;
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    int mode;
    char pad_80[4];
    unsigned int key;
    int unk_88;
    char pad_8C[0x1C];
    int unk_A8;
    char pad_AC[4];
    int unk_B0;
    int unk_B4;
    char pad_B8[0x80];
    float *matrix;
    char pad_13C[0x78];
    int (*callback)(unsigned int handle, int type, int a, int b);
} Channel;

extern int func_001404C8(Channel *self, int search);
extern int func_001420F0(Channel *self, int a, int b, int c);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0015D520(void *pool, void *block);

static __inline__ void RemoveNode(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
}

static __inline__ void ResetSortNode(Node *node)
{
    RemoveNode(node);
    node->key = 0xFFFFFFFF;
}

static __inline__ void AddAfter(Node *node, Node *head)
{
    node->next = head->next;
    node->prev = head;
    node->next->prev = node;
    node->prev->next = node;
}

static __inline__ int ReturnToList(Channel *self)
{
    System *system = self->system;
    self->unk_A8 = 0;
    self->unk_B4 = 0;
    self->unk_B0 = 0;
    if (!system) return 37;
    ResetSortNode(&self->sortNode);
    RemoveNode(&self->node);
    AddAfter(&self->node, &system->channels);
    return 0;
}

int func_001409D0(Channel *self, int mode)
{
    Real *old[16];
    int i;
    int result;
    if (!self->reals[0]) return 36;
    if (mode & 0x20) {
        if (self->unk_A8) {
            self->flags |= 0x400;
            return 0;
        }
    }
    if (mode & 0x40) func_001404C8(self, 0);
    for (i = 0; i < self->realCount; i++) {
        self->reals[i]->flags &= 0xFFFFFEFF;
        self->reals[i]->flags &= 0xFFFFFFEF;
        self->reals[i]->flags &= 0xFFFFFFBF;
        self->reals[i]->flags &= 0xFFFFFFDF;
        self->reals[i]->flags |= 0x80;
    }
    if (mode & 0x10) {
        result = func_001420F0(self, 0, 0, 0);
        if (result) return result;
    }
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        result = real->methods[12].call((char *)real + real->methods[12].delta);
        if (result) return result;
        if (self->reals[i]->sound) self->reals[i]->sound->useCount--;
    }
    if (mode & 2) {
        result = ReturnToList(self);
        if (result) return result;
        self->key = 0xFFFFFFFF;
        self->flags &= 0xFFFFFFFB;
    }
    self->flags &= 0xFFFFFFDF;
    self->flags &= 0xFFFFFF7F;
    self->flags &= 0xFFFFFEFF;
    for (i = 0; i < self->realCount; i++) old[i] = self->reals[i];
    if (mode & 8) {
        if (self->callback) self->callback(self->handle, 0, 0, 0);
    }
    for (i = 0; i < self->realCount; i++) {
        int locked;
        Sound *sound;
        if ((self->reals[i]->flags & 0x40) && old[i] == self->reals[i]) continue;
        locked = 0;
        sound = old[i]->sound;
        if (sound) {
            if (sound->methods[3].call((char *)sound + sound->methods[3].delta)) locked = 1;
        }
        if (locked) func_0014A258(self->system->lock);
        old[i]->sound = 0;
        old[i]->unk_18 = 0;
        old[i]->channel = 0;
        if (locked) func_0014A2C0(self->system->lock);
    }
    if (self->key == 0xFFFFFFFF && !(self->flags & 0x100)) {
        for (i = 0; i < self->realCount; i++) self->reals[i] = 0;
        if (mode & 4) {
            self->callback = 0;
            self->unk_88 = 0;
        }
        if (mode & 1) {
            unsigned int system = self->handle >> 28;
            unsigned int channel = self->handle & 0x0FFF0000;
            unsigned int serial = (self->serial & 0xFFFF) + 1;
            if (serial > 0xFFFF) serial = 1;
            self->handle = (system << 28) | channel | serial;
        }
    }
    if (self->matrix) {
        func_0015D520(self->system->pool, self->matrix);
        self->matrix = 0;
    }
    return 0;
}
