/* func_001618C8 -- 608 bytes.
 *
 * Stops a channel that plays a stream. Waits for the thread of the sound and
 * takes the locks it needs, unless the stream belongs to the calling thread.
 * Then stops each voice, clears its flags and removes it from the channel, and
 * takes the channel out of the list of streams. Returns the result of the last
 * stop.
 */

typedef struct Node {
    struct Node *next;                  /* 0x0 */
    struct Node *prev;                  /* 0x4 */
    void *data;                         /* 0x8 */
} Node;

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)(void *self);
} VirtualEntry;

typedef struct System {
    char pad_000[0x18];
    int thread;                         /* 0x018 */
    char pad_01C[0xCD4];
    Node *next;                         /* 0xCF0 */
    char pad_CF4[0x138];
    void *lock_E2C;                     /* 0xE2C */
    void *lock_E30;                     /* 0xE30 */
    void *lock_E34;                     /* 0xE34 */
} System;

typedef struct Codec {
    char pad_00[0xFC];
    void *file;                         /* 0xFC */
} Codec;

typedef struct Sound {
    char pad_000[0x3C];
    Codec *codec;                       /* 0x03C */
    char pad_040[0xCC];
    int state;                          /* 0x10C */
} Sound;

typedef struct Voice {
    char pad_00[0xC];
    int unk_0C;                         /* 0x0C */
    int unk_10;
    int unk_14;                         /* 0x14 */
    int unk_18;                         /* 0x18 */
    int unk_1C;
    unsigned int flags;                 /* 0x20 */
    char pad_24[0x28];
    VirtualEntry *methods;              /* 0x4C */
} Voice;

typedef struct Channel {
    System *system;                     /* 0x00 */
    char pad_04[0x10];
    Sound *sound;                       /* 0x14 */
    int unk_18;
    unsigned int mode;                  /* 0x1C */
    char pad_20[0x3C];
    volatile int stopping;                       /* 0x5C */
    char pad_60[0x10];
    Node node;                          /* 0x70 */
    unsigned int position;              /* 0x7C */
    int unk_80;
    int voiceCount;                     /* 0x84 */
    Voice *voices[16];                  /* 0x88 */
} Channel;

extern int func_00149F08(int *thread);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00169180(void *file);

static __inline__ void Remove(Node *self)
{
    self->prev->next = self->next;
    self->next->prev = self->prev;
    self->prev = self;
    self->next = self;
    self->data = 0;
}

int func_001618C8(Channel *self)
{
    int result = 0;
    int thread;
    int i;

    self->stopping = 1;
    func_00149F08(&thread);
    if (!(self->mode & 0x10000) || thread != self->system->thread) {
        if (self->sound) func_00169180(self->sound->codec->file);
        func_0014A258(self->system->lock_E30);
    }
    func_0014A258(self->system->lock_E2C);
    self->position = 0xFFFFFFFF;
    if (self->sound && self->sound->state == 7) self->sound->state = 0;
    for (i = 0; i < self->voiceCount; i++) {
        if (self->voices[i]) {
            self->voices[i]->flags &= ~0x100;
            self->voices[i]->flags &= ~0x10;
            self->voices[i]->flags &= ~0x40;
            self->voices[i]->flags &= ~0x20;
            self->voices[i]->flags |= 0x80;
            result = self->voices[i]->methods[12].function((char *)self->voices[i] +
                                                           self->voices[i]->methods[12].delta);
            self->voices[i]->unk_14 = 0;
            self->voices[i]->unk_18 = 0;
            self->voices[i]->unk_0C = 0;
            self->voices[i] = 0;
        }
    }
    func_0014A2C0(self->system->lock_E2C);
    if (!(self->mode & 0x10000) || thread != self->system->thread) {
        func_0014A2C0(self->system->lock_E30);
    }
    func_0014A258(self->system->lock_E34);
    if (self->system->next == &self->node) self->system->next = self->node.next;
    Remove(&self->node);
    func_0014A2C0(self->system->lock_E34);
    return result;
}
