/* func_0013FAF8 -- 624 bytes.
 *
 * A function of the boot executable at 0x0013FAF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a sound on a channel. Returns 37 without a sound, 36 when the channel
 * has no voice, or the error code of a step that fails. Prepares the voices
 * with func_0013FED0, pauses the channel, sets its levels when it is reset,
 * starts the voices and counts the use of the sound. The list node of the
 * sound, if it has one, moves to the front of a list of the system under a
 * lock. The channel is resumed at the end unless it is to stay paused.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;

typedef struct Vector {
    float x, y, z;
} Vector;

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, unsigned int *mode);
} Method;

typedef struct Sound {
    char pad_000[0xFC];
    int unk_0FC;
    Node *syncHead;     /* 0x100 */
    char pad_104[0xC];
    Node *listNode;     /* 0x110 */
    char pad_114[0xC];
    int useCount;       /* 0x120 */
    char pad_124[0xC];
    Method *methods;    /* 0x130 */
} Sound;

typedef struct Group {
    char pad_00[0x5C];
    int mute;           /* 0x5C */
} Group;

typedef struct System {
    char pad_000[0x528];
    Vector unk_528;
    char pad_534[0x38C];
    Group *group;       /* 0x8C0 */
    char pad_8C4[0x6C];
    Node list;          /* 0x930 */
} System;

typedef struct Channel {
    char pad_000[0x2C];
    System *system;     /* 0x02C */
    int realCount;      /* 0x030 */
    void *reals[16];    /* 0x034 */
    unsigned int handle; /* 0x074 */
    int flags;          /* 0x078 */
    char pad_07C[0xC];
    Node *syncNode;     /* 0x088 */
    unsigned int unk_08C;
    char pad_090[0x10];
    float unk_0A0;
    float unk_0A4;
} Channel;

extern void *D_001B7E8C;

extern int func_0013FED0(Channel *channel, Sound *sound, int reset);
extern int func_00140E58(Channel *channel, int paused);
extern int func_0013E8E8(Channel *channel);
extern int func_00142690(Channel *channel, int a1, int a2);
extern int func_001403E0(Channel *channel);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern void *func_001848AC(void *dst, int value, unsigned int size);
extern int func_00141C68(Channel *channel, Vector *position, Vector *velocity);
extern int func_00141B40(Channel *channel, int mute);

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

int func_0013FAF8(Channel *self, Sound *sound, int paused, int reset, int silent)
{
    int result;
    if (!sound) return 37;
    if (!self->reals[0]) return 36;
    result = func_0013FED0(self, sound, reset);
    if (result) return result;
    self->flags |= 0x100;
    result = func_00140E58(self, 1);
    if (result) return result;
    if (reset) {
        if (silent) {
            self->unk_0A0 = 0.0f;
            self->unk_0A4 = 0.0f;
        } else {
            self->unk_0A0 = 1.0f;
            self->unk_0A4 = 1.0f;
        }
        result = func_0013E8E8(self);
        if (result) return result;
        result = func_00142690(self, 0, 2);
        if (result) return result;
    }
    result = func_001403E0(self);
    if (result) return result;
    sound->useCount++;
    if (sound->listNode && self->system) {
        func_0014A258(D_001B7E8C);
        RemoveNode(sound->listNode);
        AddAfter(sound->listNode, &self->system->list);
        func_0014A2C0(D_001B7E8C);
    }
    if (reset) {
        Vector velocity;
        unsigned int mode;
        sound->methods[40].call((char *)sound + sound->methods[40].delta, &mode);
        if (mode & 0x10) {
            func_001848AC(&velocity, 0, sizeof(velocity));
            result = func_00141C68(self, &self->system->unk_528, &velocity);
            if (result) return result;
        }
        if (self->system && self->system->group->mute) {
            result = func_00141B40(self, (self->flags >> 1) & 1);
            if (result) return result;
        }
    }
    if (sound->syncHead && sound->unk_0FC) {
        self->syncNode = sound->syncHead->next;
        self->unk_08C = 0;
    }
    if (!paused) {
        result = func_00140E58(self, 0);
        if (result) return result;
    }
    return 0;
}
