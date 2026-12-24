/* func_00161050 -- 480 bytes.
 *
 * A function of the boot executable at 0x00161050; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares a channel that is made of several real channels: clears its counters,
 * takes over two values from the first real channel, gives each real channel its
 * sound and calls its method 7, then appends the channel to a list of the system
 * under a lock. Returns 0 or the first error.
 */

typedef struct Node {
    struct Node *next;  /* 0x00 */
    struct Node *prev;  /* 0x04 */
    void *data;         /* 0x08 */
} Node;

typedef struct Method {
    short offset;    /* 0x00 */
    short index;     /* 0x02 */
    int (*call)();   /* 0x04 */
} Method;

typedef struct System {
    char pad_000[0xCE0];
    Node streams;        /* 0xCE0 */
    char pad_CEC[0x148];
    void *lock;          /* 0xE34 */
} System;

typedef struct Sound {
    char pad_000[0x18];
    int field_18;             /* 0x018 */
    char pad_01C[8];
    int field_24;             /* 0x024 */
    char pad_028[4];
    int field_2C;             /* 0x02C */
    int field_30;             /* 0x030 */
    char pad_034[0x5C];
    struct Sound *parent;     /* 0x090 */
    char pad_094[0x10];
    int subsoundCount;        /* 0x0A4 */
    struct Sound *subsounds[19];  /* 0x0A8 */
    System *system;           /* 0x0F4 */
    char pad_0F8[0x50];
    struct Sound *sample;     /* 0x148 */
    char pad_14C[0xC];
    int position;             /* 0x158 */
} Sound;

typedef struct Channel {
    System *system;             /* 0x00 */
    int index;                  /* 0x04 */
    int unk_08;
    int field_0C;               /* 0x0C */
    int unk_10;
    Sound *sound;               /* 0x14 */
    int field_18;               /* 0x18 */
    int field_1C;               /* 0x1C */
    unsigned int flags;         /* 0x20 */
    int unk_24;
    int position;               /* 0x28 */
    int unk_2C;
    int field_30;               /* 0x30 */
    int field_34;               /* 0x34 */
    int field_38;               /* 0x38 */
    int field_3C;               /* 0x3C */
    float field_40;             /* 0x40 */
    float field_44;             /* 0x44 */
    int unk_48;
    Method *methods;            /* 0x4C */
    char pad_50[0xC];
    int field_5C;               /* 0x5C */
    int field_60;               /* 0x60 */
    int field_64;               /* 0x64 */
    int field_68;               /* 0x68 */
    int field_6C;               /* 0x6C */
    Node node;                  /* 0x70 */
    unsigned int field_7C;      /* 0x7C */
    int unk_80;
    int realCount;              /* 0x84 */
    struct Channel *real[16];   /* 0x88 */
} Channel;

extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);

static __inline__ void SetData(Node *node, void *data)
{
    node->data = data;
}

static __inline__ void AddBefore(Node *node, Node *head)
{
    node->prev = head->prev;
    node->next = head;
    head->prev = node;
    node->prev->next = node;
}

int func_00161050(Channel *self)
{
    Sound *sound = self->sound;
    int i;

    self->flags &= ~0x80;
    self->system = sound->system;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    if (sound->parent) {
        self->position = sound->parent->position;
    } else {
        self->position = sound->position;
    }
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_7C = 0xFFFFFFFF;
    self->field_44 = self->real[0]->field_44;
    if (self->field_44 < 100.0f) self->field_44 = 100.0f;
    self->field_40 = self->real[0]->field_40;
    for (i = 0; i < self->realCount; i++) {
        Sound *sample = sound->sample;
        int result;

        if (sample) {
            if (sample->subsoundCount) sample = sample->subsounds[i];
            sample->parent = sound;
            self->real[i]->field_1C = sample->field_18;
            self->real[i]->field_34 = sample->field_2C;
            self->real[i]->field_38 = sample->field_30;
            self->real[i]->field_3C = sample->field_24;
        }
        self->real[i]->sound = sample;
        self->real[i]->index = i;
        self->real[i]->field_18 = 0;
        self->real[i]->field_30 = -1;
        self->real[i]->field_0C = self->field_0C;
        result = self->real[i]->methods[7].call((char *)self->real[i] + self->real[i]->methods[7].offset);
        if (result) return result;
    }
    func_0014A258(self->system->lock);
    SetData(&self->node, self);
    AddBefore(&self->node, &self->system->streams);
    func_0014A2C0(self->system->lock);
    return 0;
}
