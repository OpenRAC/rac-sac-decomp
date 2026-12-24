/* func_001597C0 -- 840 bytes.
 *
 * A function of the boot executable at 0x001597C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the system. It ends every channel, the thread with its three locks and,
 * for the last initialized system, the shared parts. Then it releases the two
 * objects at 0x8C0 and 0x92C, stops and closes the output, releases the output
 * unless keepOutput is set, the second output, the channels and the locks, and
 * empties the list at 0x320. Returns the error of the first of four calls that
 * failed, otherwise 0.
 * The output pointer is tested for null again when the address of the state
 * is formed.
 */

typedef struct Pool Pool;
typedef struct Lock Lock;
typedef struct System System;
typedef struct ChannelGroup ChannelGroup;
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
} SecondOutput;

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
    SecondOutput *secondOutput;         /* 0x510 */
    char pad_514[0x4];
    unsigned int blockSize; /* 0x518 */
    unsigned int totalSize; /* 0x51C */
    char pad_520[0x3A0];
    ChannelGroup *masterGroup;           /* 0x8C0 */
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

extern Global *D_001B7E50;
extern Lock *D_001B7E8C;
extern const char D_002015C0[];

extern void func_00138FD8(Pool *pool, void *block, const char *file, int line, unsigned int type);
extern int func_0013D050(ChannelGroup *self, int argument_1);
extern int func_001409D0(Channel *self, int reason);
extern int func_0014A1E8(Lock *lock);
extern int func_0014B5D8(void *self, int flag);
extern int func_0014E258(Group *self);
extern int func_00159B08(System *self);
extern int func_0015C700(System *self, int argument_1);
extern int func_0015CC48(Thread *thread);
extern int func_0015D588(void *self);
extern int func_001606B8(void);
extern int func_00167718(void);
extern int func_0016B0E8(Output *self);

static __inline__ OutputState *GetState(Output *output)
{
    return output ? &output->state : 0;
}

static __inline__ void InitNode(Node *node)
{
    node->next = node;
    node->previous = node;
    node->data = 0;
}

int func_001597C0(System *self, int keepOutput)
{
    int result;
    int i;

    func_00159B08(self);
    func_0015C700(self, 0);
    for (i = 0; i < self->channelCount; i++) func_001409D0(&self->channels[i], 87);
    func_00159B08(self);

    if (self->threadReady) {
        func_0015CC48(&self->thread);
        self->threadReady = 0;
        func_0014A1E8(self->field_E2C);
        self->field_E2C = 0;
        func_0014A1E8(self->field_E30);
        self->field_E30 = 0;
        func_0014A1E8(self->field_E34);
        self->field_E34 = 0;
    }
    if (D_001B7E50->systemCount == 1 && self->initialized) {
        result = func_001606B8();
        if (result) return result;
        if (D_001B7E8C) {
            func_0014A1E8(D_001B7E8C);
            D_001B7E8C = 0;
        }
        result = func_00167718();
        if (result) return result;
    }
    if (self->masterGroup) {
        result = func_0013D050(self->masterGroup, 1);
        if (result) return result;
        self->masterGroup = 0;
    }
    if (self->group) {
        result = func_0014E258(self->group);
        if (result) return result;
        self->group = 0;
    }
    if (self->output) {
        if (self->output->stop) {
            self->output->state.field_04 = 0;
            self->output->stop(GetState(self->output));
        } else if (self->output->field_5C) {
            func_0016B0E8(self->output);
        }
    }
    func_0014B5D8(self->field_A88, 0);
    if (self->output) {
        if (self->output->close) {
            self->output->state.field_04 = 0;
            self->output->close(GetState(self->output));
        }
        if (!keepOutput) {
            self->output->methods[1].function((char *)self->output + self->output->methods[1].offset);
            self->output = 0;
        }
    }
    if (self->secondOutput) {
        self->secondOutput->methods[1].function((char *)self->secondOutput + self->secondOutput->methods[1].offset);
        self->secondOutput = 0;
    }
    if (self->channels) {
        int i;

        for (i = 0; i < self->channelCount; i++) {
            if (self->channels[i].field_138) {
                func_00138FD8(D_001B7E50->pool, self->channels[i].field_138, D_002015C0, 6982, 0);
                self->channels[i].field_138 = 0;
            }
        }
        func_00138FD8(D_001B7E50->pool, self->channels, D_002015C0, 6987, 0);
        self->channels = 0;
        self->channelCount = 0;
    }
    InitNode(&self->usedList);
    if (self->field_954) {
        func_0014A1E8(self->field_954);
        self->field_954 = 0;
    }
    if (self->field_958) {
        func_0014A1E8(self->field_958);
        self->field_958 = 0;
    }
    func_0015D588(self->field_96C);
    if (self->initialized) D_001B7E50->systemCount--;
    self->initialized = 0;
    return 0;
}
