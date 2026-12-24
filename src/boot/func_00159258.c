/* func_00159258 -- 1380 bytes.
 *
 * A function of the boot executable at 0x00159258; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Initializes the system with a number of channels, flags and an extra value for
 * the output. It closes the system first, chooses the output, and starts it
 * with the function at 0xB4 or, without that one, the function at 0x6C. Then it
 * creates two objects with the same name, the player and the channels, whose
 * nodes go into the list at 0x320, the locks, the thread unless the lowest bit
 * of the flags is set, and the object at 0xA88 with its default settings.
 * Returns 37 for a channel count outside 0 to 4095, 32 when the system is
 * already initialized, 43 without memory, the error of a call that failed,
 * otherwise 0. When a later step fails the system is closed again.
 * The output is tested for null before the start function is called although it
 * was used before, as the original instructions show.
 */

typedef struct Pool Pool;
typedef struct Lock Lock;
typedef struct System System;
typedef struct Mixer Mixer;
typedef struct Group Group;

typedef struct {
    int field_00;
    Pool *pool;             /* 0x04 */
    int systemCount;        /* 0x08 */
    char pad_0C[0x28];
    Lock *lock;             /* 0x34 */
} Global;

typedef struct Node {
    struct Node *next;      /* 0x0 */
    struct Node *previous;  /* 0x4 */
    void *data;             /* 0x8 */
    int field_0C;
} Node;

typedef struct {
    Node node;              /* 0x000 */
    char pad_010[0x128];
    void *field_138;        /* 0x138 */
    char pad_13C[0x84];
} Channel;                  /* 0x1C0 */

/* One entry of a method table: the offset to add to the object, and the
   function. */
typedef struct {
    short offset;           /* 0x0 */
    short index;            /* 0x2 */
    int (*function)(void *self); /* 0x4 */
} Method;

typedef struct {
    int field_00;
    int field_04;           /* 0x4 */
} OutputState;

typedef struct {
    char pad_00[0x18];
    const Method *methods;  /* 0x18 */
    OutputState state;      /* 0x1C */
    char pad_24[0x38];
    void *field_5C;         /* 0x5C */
    char pad_60[0xC];
    int (*init)(OutputState *state, int driver, unsigned int flags, int *rate,
                int channels, int *format, unsigned int bufferSize,
                unsigned int bufferCount, void *extra);     /* 0x6C */
    int (*close)(OutputState *state);                       /* 0x70 */
    char pad_74[0x40];
    int (*initEx)(OutputState *state, int driver, unsigned int flags, int *rate,
                  int channels, int *format, int *speakerMode,
                  unsigned int bufferSize, unsigned int bufferCount,
                  int argument_9, int argument_10, void *extra); /* 0xB4 */
    char pad_B8[0x4];
    int (*stop)(OutputState *state);                        /* 0xBC */
} Output;

typedef struct {
    char pad_00[0x18];
    const Method *methods;  /* 0x18 */
    char pad_1C[0x18];
    System *system;         /* 0x34 */
} Player;

typedef struct {
    char field_00[0x128];
} Thread;

struct System {
    char pad_000[0x10];
    int initialized;        /* 0x010 */
    int field_14;
    int field_18;           /* 0x018 */
    unsigned int flags;     /* 0x01C */
    char pad_020[0x134];
    int channelCount;       /* 0x154 */
    Channel *channels;      /* 0x158 */
    char pad_15C[0x1C4];
    Node usedList;          /* 0x320 */
    char pad_330[0x1C0];
    Output *output;         /* 0x4F0 */
    int outputType;         /* 0x4F4 */
    int format;             /* 0x4F8 */
    int rate;               /* 0x4FC */
    char pad_500[0x8];
    int outputChannels;     /* 0x508 */
    int driver;             /* 0x50C */
    Player *player;         /* 0x510 */
    char pad_514[0x4];
    unsigned int blockSize; /* 0x518 */
    unsigned int totalSize; /* 0x51C */
    char pad_520[0x3A0];
    Mixer *mixer;           /* 0x8C0 */
    char pad_8C4[0x68];
    Group *group;           /* 0x92C */
    char pad_930[0x24];
    Lock *field_954;        /* 0x954 */
    Lock *field_958;        /* 0x958 */
    char pad_95C[0x10];
    char field_96C[0x8];    /* 0x96C */
    System *field_974;      /* 0x974 */
    char pad_978[0xC];
    int speakerMode;        /* 0x984 */
    char pad_988[0x100];
    char field_A88[0x278];  /* 0xA88 */
    Thread thread;          /* 0xD00 */
    int threadReady;        /* 0xE28 */
    Lock *field_E2C;        /* 0xE2C */
    Lock *field_E30;        /* 0xE30 */
    Lock *field_E34;        /* 0xE34 */
};

typedef struct {
    int field_00[31];
} Settings;                 /* 0x7C */

extern Global *D_001B7E50;
extern Lock *D_001B7E8C;
extern const char D_002015C0[];
extern const char D_002016A0[];
extern const char D_002016B8[];
extern const Settings D_002016D0;

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void *func_00139130(Pool *pool, int size, const char *file, int line, unsigned int type);
extern Channel *func_00143E58(Channel *self, int index, System *system);
extern int func_00144E08(Channel *self, Mixer *mixer);
extern int func_00149F08(int *value);
extern int func_0014A108(Lock **result, int use_static);
extern int func_0014A5E8(void *self, System *system, int argument_2, int argument_3);
extern int func_00157E68(System *self, int type);
extern int func_00158800(System *self, int speakerMode);
extern int func_001597C0(System *self, int keepOutput);
extern int func_0015A730(System *self, const char *name, Mixer **result);
extern int func_0015B4C0(void *self);
extern int func_0015BD50(System *self);
extern int func_0015C328(System *self, const char *name, Group **result);
extern int func_0015C610(System *self, const Settings *settings, int argument_2);
extern int func_0015CE10(Thread *thread, const char *name, int (*function)(void *), void *argument,
                         int priority, int argument_5, int stackSize, int argument_7, int argument_8);
extern int func_0016AB40(Player *self, int count);
extern Player *func_0016ACE0(void *memory);

static __inline__ OutputState *GetState(Output *output)
{
    return output ? &output->state : 0;
}

static __inline__ int WantsThread(unsigned int flags)
{
    return !(flags & 1);
}

static __inline__ Player *NewPlayer(void)
{
    void *memory = func_00138058(D_001B7E50->pool, 0x100, D_002015C0, 6363, 0, 0);
    if (memory) memory = func_0016ACE0(memory);
    return memory;
}

static __inline__ void ConstructChannel(Channel *channel, int index, System *system)
{
    if (channel) func_00143E58(channel, index, system);
}

static __inline__ void InsertAfter(Node *node, Node *position)
{
    node->next = position->next;
    node->previous = position;
    node->next->previous = node;
    node->previous->next = node;
}

int func_00159258(System *self, int channelCount, unsigned int flags, void *extra)
{
    Settings settings;
    int maxChannels = 4096;
    int result;
    int i;

    if (channelCount < 0 || channelCount >= maxChannels) return 37;
    if (self->initialized) return 32;
    result = func_001597C0(self, 1);
    if (result) return result;
    self->flags = flags;
    func_00149F08(&self->field_18);
    result = func_00157E68(self, self->outputType);
    if (result) return result;

    if (self->output->initEx) {
        int speakerMode;

        self->output->state.field_04 = 0;
        speakerMode = self->speakerMode;
        result = self->output->initEx(GetState(self->output), self->driver, flags, &self->rate,
                                      self->outputChannels, &self->format, &speakerMode,
                                      self->blockSize, self->totalSize / self->blockSize,
                                      0, 0, extra);
        if (result) return result;
        if (speakerMode != self->speakerMode) func_00158800(self, speakerMode);
    } else if (self->output->init) {
        int outputChannels = self->outputChannels;

        self->output->state.field_04 = 0;
        result = self->output->init(GetState(self->output), self->driver, flags, &self->rate,
                                    outputChannels, &self->format, self->blockSize,
                                    self->totalSize / self->blockSize, extra);
        if (result) return result;
    }

    result = func_0015A730(self, D_002016A0, &self->mixer);
    if (result) goto fail;
    result = func_0015C328(self, D_002016A0, &self->group);
    if (result) goto fail;

    if (channelCount > 0) {
        self->player = NewPlayer();
        if (!self->player) {
            func_0015BD50(self);
            return 43;
        }
        self->player->system = self;
        result = func_0016AB40(self->player, channelCount);
        if (result) goto fail;
    }
    self->channelCount = channelCount;
    if (channelCount) {
        self->channels = func_00139130(D_001B7E50->pool, channelCount * sizeof(Channel), D_002015C0, 6388, 0);
        if (!self->channels) {
            func_0015BD50(self);
            return 43;
        }
        for (i = 0; i < self->channelCount; i++) {
            ConstructChannel(&self->channels[i], i, self);
            InsertAfter(&self->channels[i].node, &self->usedList);
            func_00144E08(&self->channels[i], self->mixer);
        }
    }

    if (!D_001B7E8C) {
        result = func_0014A108(&D_001B7E8C, 0);
        if (result) goto fail;
    }
    if (!self->field_958) {
        result = func_0014A108(&self->field_958, 0);
        if (result) goto fail;
    }
    if (!self->field_954) {
        result = func_0014A108(&self->field_954, 0);
        if (result) goto fail;
    }
    if (!self->threadReady && WantsThread(self->flags)) {
        result = func_0014A108(&self->field_E2C, 0);
        if (result) goto fail;
        result = func_0014A108(&self->field_E30, 0);
        if (result) goto fail;
        result = func_0014A108(&self->field_E34, 0);
        if (result) goto fail;
        result = func_0015CE10(&self->thread, D_002016B8, func_0015B4C0, self, 2, 0, 0x4000, 0, 10);
        if (result) goto fail;
        self->threadReady = 1;
    }
    if (!D_001B7E50->lock) {
        result = func_0014A108(&D_001B7E50->lock, 0);
        if (result) goto fail;
    }
    settings = D_002016D0;
    result = func_0014A5E8(self->field_A88, self, 0, 1);
    if (result) goto fail;
    result = func_0015C610(self, &settings, 0);
    if (result) goto fail;
    self->field_974 = self;
    self->initialized = 1;
    D_001B7E50->systemCount++;
    return 0;

fail:
    func_0015BD50(self);
    return result;
}
