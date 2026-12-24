/* func_00142520 -- 364 bytes.
 *
 * A function of the boot executable at 0x00142520; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Tells whether a channel is playing: asks the real voices one after another
 * until one says yes. When none does, a channel with a further sound waiting
 * still counts as playing and gets a flag, any other channel gives up its
 * index and goes to the end of the sorted list of the system. Returns 0 or
 * an error code: 37 without a place for the result, 36 without a voice, or the
 * error of a voice. The game writes the 0 of the result a second time when the
 * first voice has flag 0x80.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
    unsigned int priority;
} Node;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int *playing, int arg2);
} Method;
typedef struct Real {
    char pad_00[0x20];
    int flags;
    char pad_24[0x28];
    Method *methods;
} Real;
typedef struct System {
    char pad_000[0x4E0];
    Node sorted;
} System;
typedef struct Channel {
    char pad_00[0x10];
    Node node;
    char pad_20[0xC];
    System *system;
    int realCount;
    Real *reals[16];
    unsigned int handle;
    int flags;
    char pad_7C[0x8];
    unsigned int index;
    char pad_88[0x20];
    int unk_A8;
} Channel;

static __inline__ int IsUsed(Node *node)
{
    return node->data != 0;
}

static __inline__ void Remove(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
    node->priority = 0xFFFFFFFF;
}

static __inline__ void AddBefore(Node *node, Node *head, void *data)
{
    node->prev = head->prev;
    node->next = head;
    head->prev = node;
    node->prev->next = node;
    node->data = data;
}

int func_00142520(Channel *self, int *playing)
{
    int i;
    int realPlaying;
    if (!playing) return 37;
    *playing = 0;
    if (!self->reals[0]) return 36;
    if (self->reals[0]->flags & 0x80) {
        *playing = 0;
        return 0;
    }
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        int result = real->methods[32].call((char *)real + real->methods[32].delta, &realPlaying, 0);
        if (result) {
            return result;
        } else if (realPlaying) {
            *playing = 1;
            break;
        }
    }
    if (!*playing) {
        if (self->unk_A8) {
            self->flags |= 0x400;
            *playing = 1;
            return 0;
        }
        self->index = 0xFFFFFFFF;
        if (IsUsed(&self->node)) {
            Remove(&self->node);
            AddBefore(&self->node, &self->system->sorted, self);
        }
    }
    return 0;
}
