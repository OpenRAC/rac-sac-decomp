/* func_0015AED8 -- 1328 bytes.
 *
 * A function of the boot executable at 0x0015AED8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the memory used by a system: adds the size of the system and of its
 * parts to a table of sizes and asks each part to add its own. With a table
 * a part is counted once and marked, without one the marks are cleared.
 * Returns 0 or the first error. Three small functions follow in the same
 * unit: two set up a list node that points to itself, one tears the system
 * down and frees it when bit 0 of its second argument is set.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int *used);
} Method;
typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
    unsigned int priority;
} Node;
typedef struct Sound {
    Node node;
    char pad_010[0x120];
    Method *methods;
} Sound;
typedef struct Channel {
    char pad_000[0x1B8];
    Method *methods;
    char pad_1BC[4];
} Channel;
typedef struct Output {
    char pad_00[0x1C];
    char state[0xD8];
    int (*countMemory)(void *state, int *used);
} Output;
typedef struct SecondOutput {
    char pad_00[0xF8];
    int counted;
} SecondOutput;
typedef struct Plugins {
    int counted;
} Plugins;
typedef struct Group {
    Node node;
    char pad_10[0x54];
    Method *methods;
} Group;
typedef struct SoundGroup {
    char pad_00[0xC];
    int counted;
} SoundGroup;
typedef struct BufferPool {
    int counted;
    char pad_04[8];
    Method *methods;
} BufferPool;
typedef struct SlotGroup {
    char pad_000[0xC];
    int counted;
    char pad_010[0x244];
    Method *methods;
} SlotGroup;
typedef struct Thread {
    int counted;
} Thread;
typedef struct System {
    char pad_000[0x20];
    Node sounds;
    char pad_030[0x124];
    int channelCount;
    Channel *channels;
    char pad_15C[0x394];
    Output *output;
    char pad_4F4[0x1C];
    SecondOutput *secondOutput;
    char pad_514[0x1F8];
    Plugins *plugins;
    char pad_710[0x1B4];
    Node groups;
    char pad_8D4[0x58];
    SoundGroup *soundGroup;
    char pad_930[0x1C];
    char unk_94C[8];
    void *unk_954;
    void *unk_958;
    char pad_95C[0x10];
    BufferPool bufferPool;
    char pad_97C[0x10C];
    SlotGroup slotGroup;
    char pad_CE0[0x20];
    Thread thread;
    char pad_D04[0x120];
    const void *unk_E24;
    char pad_E28[4];
    void *unk_E2C;
    void *unk_E30;
    void *unk_E34;
    char pad_E38[0x38];
    const void *unk_E70;
    char pad_E74[4];
} System;
typedef struct ModuleState {
    char pad_00[0x34];
    void *unk_34;
} ModuleState;

extern ModuleState *D_001B7E50;
extern int D_001B7E5C;
extern void *D_001B7E8C;
extern const int D_00200A80[];
extern Method D_002010C0[];
extern const char D_002015A0[];
extern const int D_002017C0[];

extern void func_00115858(void *block);
extern void func_00138AC0(void *self, const char *file, int line);
extern void func_001494C8(int *used, int index, int size);
extern int func_0014A4E8(void);
extern int func_0014E820(SoundGroup *self, int *used);
extern int func_0015CFF8(Thread *self, int *used);
extern int func_0016ADA0(SecondOutput *self, int *used);
extern int func_0016D9D8(Plugins *self, int *used);

static __inline__ int CountSecondOutput(SecondOutput *self, int *used)
{
    int result;

    if (used) {
        if (self->counted) return 0;
        result = func_0016ADA0(self, used);
        if (result) return result;
        self->counted = 1;
    } else {
        result = func_0016ADA0(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}

static __inline__ int CountPlugins(Plugins *self, int *used)
{
    int result;

    if (used) {
        if (self->counted) return 0;
        result = func_0016D9D8(self, used);
        if (result) return result;
        self->counted = 1;
    } else {
        result = func_0016D9D8(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}

static __inline__ int CountSoundGroup(SoundGroup *self, int *used)
{
    int result;

    if (used) {
        if (self->counted) return 0;
        result = func_0014E820(self, used);
        if (result) return result;
        self->counted = 1;
    } else {
        result = func_0014E820(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}

static __inline__ int CountBufferPool(BufferPool *self, int *used)
{
    int result;

    if (used) {
        if (self->counted) return 0;
        result = self->methods[1].call((char *)self + self->methods[1].delta, used);
        if (result) return result;
        self->counted = 1;
    } else {
        result = self->methods[1].call((char *)self + self->methods[1].delta, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}

static __inline__ int CountThread(Thread *self, int *used)
{
    int result;

    if (used) {
        if (self->counted) return 0;
        result = func_0015CFF8(self, used);
        if (result) return result;
        self->counted = 1;
    } else {
        result = func_0015CFF8(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}

static __inline__ int CountSlotGroup(SlotGroup *self, int *used)
{
    int result;

    if (used) {
        if (self->counted) return 0;
        result = self->methods[1].call((char *)self + self->methods[1].delta, used);
        if (result) return result;
        self->counted = 1;
    } else {
        result = self->methods[1].call((char *)self + self->methods[1].delta, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}

int func_0015AED8(System *self, int *used)
{
    Node *node;

    func_001494C8(used, 2, sizeof(System));
    for (node = self->sounds.next; node != &self->sounds; node = node->next) {
        Sound *sound = (Sound *)node;
        int result = sound->methods[2].call((char *)sound + sound->methods[2].delta, used);

        if (result) return result;
    }
    if (D_001B7E8C) func_001494C8(used, 2, D_001B7E5C);
    if (self->channels) {
        int i;

        for (i = 0; i < self->channelCount; i++) {
            int result = self->channels[i].methods[2].call((char *)&self->channels[i] + self->channels[i].methods[2].delta, used);

            if (result) return result;
        }
    }
    if (self->output) {
        if (self->output->countMemory) {
            int result = self->output->countMemory(self->output->state, used);

            if (result) return result;
        }
    }
    if (self->secondOutput) {
        int result = CountSecondOutput(self->secondOutput, used);

        if (result) return result;
    }
    if (self->plugins) {
        int result = CountPlugins(self->plugins, used);

        if (result) return result;
    }
    for (node = self->groups.next; node != &self->groups; node = node->next) {
        Group *group = (Group *)node;
        int result = group->methods[2].call((char *)group + group->methods[2].delta, used);

        if (result) return result;
    }
    if (self->soundGroup) {
        int result = CountSoundGroup(self->soundGroup, used);

        if (result) return result;
    }
    if (self->unk_954) func_001494C8(used, 2, D_001B7E5C);
    if (D_001B7E50->unk_34) func_001494C8(used, 2, D_001B7E5C);
    if (self->unk_958) func_001494C8(used, 2, D_001B7E5C);
    {
        int result = CountBufferPool(&self->bufferPool, used);

        if (result) return result;
    }
    {
        int result = CountThread(&self->thread, used);

        if (result) return result;
    }
    if (self->unk_E2C) func_001494C8(used, 2, D_001B7E5C);
    if (self->unk_E30) func_001494C8(used, 2, D_001B7E5C);
    if (self->unk_E34) func_001494C8(used, 2, D_001B7E5C);
    {
        int result = CountSlotGroup(&self->slotGroup, used);

        if (result) return result;
    }
    func_001494C8(used, 2, func_0014A4E8());
    return 0;
}

void func_0015B360(Node *self)
{
    self->next = self;
    self->prev = self;
    self->data = 0;
}

void func_0015B370(Node *self)
{
    self->priority = 0xFFFFFFFF;
    self->next = self;
    self->prev = self;
    self->data = 0;
}

void func_0015B390(System *self, int flags)
{
    self->unk_E70 = D_00200A80;
    self->unk_E24 = D_002017C0;
    self->slotGroup.methods = D_002010C0;
    func_00138AC0(self->unk_94C, D_002015A0, 0);
    if (flags & 1) func_00115858(self);
}
