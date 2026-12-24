/* func_00164118 -- 3964 bytes.
 *
 * A function of the boot executable at 0x00164118; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens a sound bank from the file of a codec. Reads the 48-byte bank header,
 * decodes it when a key is given and the first four bytes are not one of two
 * known texts, and checks the version, the count and the mode. The table of
 * sample headers is read into memory, or taken from a list of tables that are
 * already loaded when the version is 0x40000 or more. Then it walks the
 * samples: it notes the address and the data offset of each one, adjusts the
 * header in place, finds the largest channel count and refuses modes that are
 * not possible. When needed it creates a second codec, collects the blocks
 * that follow the sample headers, and allocates the buffers. Returns 0, the
 * error of a call that failed, or 19, 25, 43, 76, 79 or 81. As in the original,
 * the third text comparison of the first four bytes is made although the result
 * is 25 either way, and the method table of the new codec is stored once for
 * each level of its construction.
 */

typedef struct Pool Pool;

typedef struct {
    int unk_00;
    Pool *pool;             /* 0x04 */
} Global;

typedef struct Node {
    struct Node *next;      /* 0x0 */
    struct Node *previous;  /* 0x4 */
    void *data;             /* 0x8 */
} Node;

typedef struct {
    Node node;              /* 0x0 */
    unsigned int priority;  /* 0xC */
} PriorityNode;

typedef struct {
    char pad_000[0x184];
    int flags;              /* 0x184 */
} File;

typedef struct {
    char pad_00[0x1C];
    char state[0x88];       /* 0x1C */
    int (*checkMode)(void *state, unsigned int mode, int argument_2); /* 0xA4 */
} Output;

typedef struct {
    char pad_000[0x4F0];
    Output *output;         /* 0x4F0 */
    char pad_4F4[0x10];
    int maxChannels;        /* 0x504 */
} System;

typedef struct {
    char id[4];             /* 0x00 */
    int sampleCount;        /* 0x04 */
    int tableSize;          /* 0x08 */
    int dataSize;           /* 0x0C */
    unsigned int version;   /* 0x10 */
    int mode;               /* 0x14 */
    int unk_18[6];          /* 0x18 */
} BankHeader;               /* 0x30 */

typedef struct {
    unsigned short size;    /* 0x00 */
    char name[30];          /* 0x02 */
    int unk_20;
    int dataSize;           /* 0x24 */
    int unk_28;
    int unk_2C;
    unsigned int mode;      /* 0x30 */
    int unk_34;
    unsigned short unk_38;
    short unk_3A;
    unsigned short unk_3C;
    unsigned short channels; /* 0x3E */
    float minDistance;      /* 0x40 */
    float maxDistance;      /* 0x44 */
    int longSize;           /* 0x48 */
    unsigned short unk_4C;
    unsigned short unk_4E;
} SampleHeader;             /* 0x50 */

typedef struct {
    int unk_00;
    int dataSize;           /* 0x4 */
} ShortHeader;              /* 0x8 */

typedef struct {
    Node node;              /* 0x00 */
    BankHeader header;      /* 0x0C */
    SampleHeader **samples; /* 0x3C */
    ShortHeader **shortSamples; /* 0x40 */
    char *table;            /* 0x44 */
    int useCount;           /* 0x48 */
} SharedTable;              /* 0x4C */

typedef struct {
    char pad_00[0x2C];
    int (*getFormat)(void *state, int index, void *format); /* 0x2C */
    PriorityNode node;      /* 0x30 */
    char pad_40[0x30];
} Description;              /* 0x70 */

typedef struct {
    PriorityNode node;      /* 0x000 */
    System *system;         /* 0x010 */
    Global *global;         /* 0x014 */
    const void *methods;    /* 0x018 */
    int sampleCount;        /* 0x01C */
    void *format;           /* 0x020 */
    char pad_024[0xC];
    int (*read)();          /* 0x030 */
    int (*seek)();          /* 0x034 */
    int (*metadata)();      /* 0x038 */
    int unk_3C;
    void *formatMemory;     /* 0x040 */
    int type;               /* 0x044 */
    Description description; /* 0x048 */
    int dataOffset;         /* 0x0B8 */
    char pad_0BC[0xC];
    int flags;              /* 0x0C8 */
    int unk_CC;
    void *buffer;           /* 0x0D0 */
    int bufferSize;         /* 0x0D4 */
    char *decodeBuffer;     /* 0x0D8 */
    char *decodeMemory;     /* 0x0DC */
    int unk_E0;
    int decodeSize;         /* 0x0E4 */
    char pad_0E8[8];
    unsigned int mode;      /* 0x0F0 */
    unsigned int originalMode; /* 0x0F4 */
    int unk_F8;
    File *file;             /* 0x0FC */
} Codec;

typedef struct {
    Codec codec;            /* 0x000 */
    int unk_100;
    int unk_104;
    BankHeader header;      /* 0x108 */
    SampleHeader **samples; /* 0x138 */
    ShortHeader **shortSamples; /* 0x13C */
    SampleHeader *first;    /* 0x140 */
    int *offsets;           /* 0x144 */
    int unk_148;
    SharedTable *shared;    /* 0x14C */
    char **blocks;          /* 0x150 */
    Codec *decoder;         /* 0x154 */
    int maxChannels;        /* 0x158 */
    unsigned int openMode;  /* 0x15C */
} BankCodec;

typedef struct {
    char pad_00[0x3C];
    const char *key;        /* 0x3C */
    char pad_40[0x1C];
    int channelMode;        /* 0x5C */
} OpenInfo;

extern Global *D_001B7E50;
extern Node D_001B7F18;
extern const char D_00200F40[];
extern const char D_00201BE0[];
extern const char D_00201C40[];
extern const char D_00201C48[];
extern const char D_00201C50[];
extern const char D_00201C58[];
extern const char D_00201C78[];

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_00138FD8(Pool *pool, void *memory, const char *file, int line, int type);
extern void *func_00139130(Pool *pool, int size, const char *file, int line, int type);
extern void func_0013DA78(Node *node);
extern void func_00145588(PriorityNode *node);
extern int func_001532B0(const char *text);
extern int func_001534B8(const char *a, const char *b, int count);
extern int func_001638A0();
extern int func_001638C8();
extern int func_001638E8();
extern int func_00163918(void *state, int index, void *format);
extern Description *func_00167338(void);
extern int func_001682C0(File *file, void *buffer, unsigned int size, unsigned int count, unsigned int *read);
extern int func_00168900(File *file, int position, int origin);
extern void *memcpy(void *to, const void *from, unsigned int size);
extern int func_00184670(const void *a, const void *b, int size);

#define REVERSE_BITS(x) \
    ((((x) & 0x01) << 7) | (((x) & 0x02) << 5) | (((x) & 0x04) << 3) | (((x) & 0x08) << 1) | \
     (((x) & 0x10) >> 1) | (((x) & 0x20) >> 3) | (((x) & 0x40) >> 5) | (((x) & 0x80) >> 7))

static __inline__ void *GetState(Output *output)
{
    return output ? output->state : 0;
}

static __inline__ SharedTable *NewSharedTable(void)
{
    SharedTable *self = func_00138058(D_001B7E50->pool, sizeof(SharedTable), D_00201C58, 320, 0, 0);

    if (self) func_0013DA78(&self->node);
    return self;
}

static __inline__ void InsertBefore(Node *node, Node *position)
{
    node->previous = position->previous;
    node->next = position;
    position->previous = node;
    node->previous->next = node;
}

static __inline__ void ConstructPriorityNode(PriorityNode *self)
{
    func_0013DA78(&self->node);
    func_00145588(self);
}

static __inline__ void ConstructPlugin(Codec *self)
{
    ConstructPriorityNode(&self->node);
    self->methods = D_00200F40;
    self->global = D_001B7E50;
}

static __inline__ void ConstructCodec(Codec *self)
{
    ConstructPlugin(self);
    self->methods = D_00201BE0;
    ConstructPriorityNode(&self->description.node);
    self->read = func_001638A0;
    self->seek = func_001638C8;
    self->metadata = func_001638E8;
}

static __inline__ Codec *NewDecoder(void)
{
    Codec *self = func_00139130(D_001B7E50->pool, 740, D_00201C58, 1034, 0);

    if (self) {
        ConstructCodec(self);
        self->methods = D_00201BE0;
        self->type = 0;
        self->unk_F8 = 0;
    }
    return self;
}

int func_00164118(BankCodec *self, unsigned int mode, OpenInfo *info)
{
    int result;
    unsigned int count;
    int i;
    int offset;
    int headerSize;
    int dataOffset;
    char *table;
    SharedTable *shared;
    int found;

    D_001B7E50 = self->codec.global;
    self->codec.unk_F8 = 0;
    self->codec.sampleCount = 0;
    self->codec.format = 0;
    self->codec.type = 8;
    result = func_00168900(self->codec.file, 0, 0);
    if (result) return result;
    result = func_001682C0(self->codec.file, &self->header, 1, sizeof(BankHeader), &count);
    if (result) return result;
    if (count != sizeof(BankHeader)) return 19;

    if (info && info->key) {
        if (func_001534B8(self->header.id, D_00201C40, 4) && func_001534B8(self->header.id, D_00201C48, 4)) {
            unsigned char *bytes = (unsigned char *)&self->header;
            int position = 0;
            int length = func_001532B0(info->key);

            for (i = 0; i < (int)sizeof(BankHeader); i++) {
                unsigned char value;

                value = bytes[i] ^ info->key[position];
                bytes[i] = REVERSE_BITS(value);
                value = bytes[i] ^ info->key[position];
                bytes[i] = REVERSE_BITS(value);
                position++;
                if (position >= length) position = 0;
            }
            self->codec.file->flags |= 0x400;
        }
    }

    if (!func_001534B8(self->header.id, D_00201C40, 4)) {
        result = func_00168900(self->codec.file, -24, 1);
        if (result) return result;
    } else if (func_001534B8(self->header.id, D_00201C48, 4)) {
        if (!func_001534B8(self->header.id, D_00201C50, 4)) return 25;
        return 25;
    }
    if (self->header.version <= 0x30000) return 81;

    self->codec.dataOffset = 0;
    self->codec.flags |= 2;
    if (self->header.mode & 0x20) self->codec.flags |= 8;
    if (self->header.sampleCount < 1) return 19;
    if (self->header.mode & 1) return 25;
    self->unk_100 = (self->header.mode >> 4) & 1;
    if (self->unk_100) {
        if (mode & 0x80) return 25;
        if (mode & 0x40) return 25;
        if (self->codec.system->output->checkMode) {
            if (self->codec.system->output->checkMode(GetState(self->codec.system->output), mode, 0) >= 2) return 25;
        }
    }

    found = 0;
    shared = 0;
    if (self->header.version >= 0x40000) {
        shared = (SharedTable *)D_001B7F18.next;
        while (shared != (SharedTable *)&D_001B7F18) {
            if (!func_00184670(&self->header, &shared->header, sizeof(BankHeader))) {
                found = 1;
                break;
            }
            shared = (SharedTable *)shared->node.next;
        }
    }

    if (found) {
        result = func_00168900(self->codec.file, self->header.tableSize, 1);
        if (result) return result;
        self->samples = shared->samples;
        self->shortSamples = shared->shortSamples;
        table = shared->table;
        shared->useCount++;
        self->shared = shared;
    } else {
        if (self->header.version >= 0x40000) {
            self->shared = NewSharedTable();
            if (!self->shared) return 43;
            InsertBefore(&self->shared->node, &D_001B7F18);
            self->shared->useCount = 0;
            self->shared->header = self->header;
        }
        if (self->header.mode & 2) {
            self->shortSamples = func_00139130(D_001B7E50->pool, self->header.sampleCount * sizeof(ShortHeader *), D_00201C58, 335, 0);
            if (!self->shortSamples) return 43;
        } else {
            self->samples = func_00139130(D_001B7E50->pool, self->header.sampleCount * sizeof(SampleHeader *), D_00201C58, 343, 0);
            if (!self->samples) return 43;
        }
        table = func_00139130(D_001B7E50->pool, self->header.tableSize, D_00201C58, 354, 0);
        if (!table) return 43;
        if (self->shared) {
            self->shared->samples = self->samples;
            self->shared->shortSamples = self->shortSamples;
            self->shared->table = table;
        }
        result = func_001682C0(self->codec.file, table, 1, self->header.tableSize, &count);
        if (result) {
            func_00138FD8(D_001B7E50->pool, table, D_00201C58, 370, 0);
            return result;
        }
        if (count != self->header.tableSize) {
            func_00138FD8(D_001B7E50->pool, table, D_00201C58, 375, 0);
            return 19;
        }
    }

    headerSize = self->header.tableSize + 24;
    if (self->header.version >= 0x40000) headerSize = self->header.tableSize + 48;
    self->codec.dataOffset = headerSize;

    self->offsets = func_00139130(D_001B7E50->pool, self->header.sampleCount * sizeof(int), D_00201C58, 388, 0);
    if (!self->offsets) {
        func_00138FD8(D_001B7E50->pool, table, D_00201C58, 391, 0);
        return 43;
    }

    self->codec.format = 0;
    offset = 0;
    dataOffset = self->codec.dataOffset;
    self->first = 0;
    if ((mode & 0x60) && !(self->codec.originalMode & 0x60)) mode &= ~0x60;
    if ((self->codec.mode & 0x60) && !(self->codec.originalMode & 0x60)) self->codec.mode &= ~0x60;
    self->openMode = mode;

    for (i = 0; i < self->header.sampleCount; i++) {
        if ((self->header.mode & 2) && i) {
            ShortHeader *shortSample = (ShortHeader *)(table + offset);

            offset += sizeof(ShortHeader);
            self->shortSamples[i] = shortSample;
            self->offsets[i] = dataOffset;
            dataOffset += shortSample->dataSize;
            self->maxChannels = self->first->channels;
            if ((self->codec.mode & 0x40) && self->maxChannels > self->codec.system->maxChannels) return 76;
            if (self->first->mode & 0x2000000) return 25;
            if (self->first->mode & 0x1000000) return 25;
            if (self->first->mode & 0x400000) return 25;
            if ((self->first->mode & 0x200) && self->first->channels > 2 && !(mode & 0x80)) return 76;
            if (info && info->channelMode) {
                if (info->channelMode == 1) self->first->mode |= 0x400;
                else if (info->channelMode == 2) self->first->mode |= 0x800;
                else if (info->channelMode == 3) self->first->mode |= 0x10000;
            }
        } else {
            SampleHeader *sample = (SampleHeader *)(table + offset);
            SampleHeader header;

            if (!i) self->first = sample;
            if (!(self->header.mode & 2)) self->samples[i] = sample;
            if (sample->name[0]) {
                self->offsets[i] = dataOffset;
            } else {
                if (!i) return 19;
                self->offsets[i] = self->offsets[i - 1];
            }
            header = *sample;
            if (header.name[0]) dataOffset += header.dataSize;
            offset += header.size;
            header.unk_4C <<= 2;
            header.unk_4E <<= 2;
            if (header.minDistance == header.maxDistance) {
                header.minDistance = 1.0f;
                header.maxDistance = 10000.0f;
            }
            *sample = header;
            if (!sample->channels) return 19;
            if (sample->channels > self->maxChannels) self->maxChannels = sample->channels;
            if ((self->codec.mode & 0x40) && self->maxChannels > self->codec.system->maxChannels) return 76;
            if ((sample->mode & 0x1000000) && !(mode & 0x20)) return 25;
            if (sample->mode & 0x400000) return 25;
            if ((sample->mode & 0x200) && sample->channels > 2 && !(mode & 0x80)) return 76;
            if (mode & 8) {
                if (sample->mode & 0x1000) {
                    sample->mode &= ~0x1000;
                    sample->mode |= 0x80000;
                } else if (sample->mode & 0x100000) {
                    sample->mode &= ~0x100000;
                    sample->mode |= 0x2000;
                }
            }
            if (info && info->channelMode) {
                if (info->channelMode == 1) sample->mode |= 0x400;
                else if (info->channelMode == 2) sample->mode |= 0x800;
                else if (info->channelMode == 3) sample->mode |= 0x10000;
            }
        }
    }

    if (self->first->mode & 0x2000000) return 25;
    if (self->first->mode & 0x1000000) return 25;
    if (self->first->mode & 0x400000) return 25;
    if (self->first->mode & 0x200) return 25;
    if ((self->first->mode & 0x800000) && (mode & 0x40)) {
        self->decoder = NewDecoder();
        if (!self->decoder) return 43;
        self->codec.unk_E0 = self->maxChannels * 28;
        self->codec.decodeSize = self->maxChannels * 56;
        memcpy(&self->decoder->description, func_00167338(), sizeof(Description));
        self->decoder->description.getFormat = func_00163918;
        self->decoder->file = self->codec.file;
        self->decoder->formatMemory = func_00139130(D_001B7E50->pool, 296, D_00201C58, 1047, 0);
        if (!self->decoder->formatMemory) return 43;
        self->decoder->format = self->decoder->formatMemory;
        self->decoder->decodeSize = self->codec.decodeSize;
    }

    if (!(self->header.mode & 2)) {
        offset = 0;
        for (i = 0; i < self->header.sampleCount; i++) {
            SampleHeader *sample = (SampleHeader *)(table + offset);

            if (sample->mode & 0x80000000) {
                char *block = (char *)(sample + 1);

                if (!func_001534B8(block, D_00201C78, 4)) {
                    if (!self->blocks) {
                        self->blocks = func_00139130(D_001B7E50->pool, self->header.sampleCount * sizeof(char *), D_00201C58, 1120, 0);
                        if (!self->blocks) return 43;
                    }
                    self->blocks[i] = block;
                }
            }
            if (sample->size == 0xFFFF) {
                if (sample->longSize < sample->size) return 79;
                offset += sample->longSize;
            } else {
                offset += sample->size;
            }
        }
    }

    if (!(mode & 0x200)) {
        if (self->codec.bufferSize) {
            self->codec.buffer = func_00139130(D_001B7E50->pool, self->codec.bufferSize, D_00201C58, 1159, 0);
            if (!self->codec.buffer) return 43;
        }
        if (self->codec.decodeSize) {
            self->codec.decodeMemory = func_00139130(D_001B7E50->pool, self->codec.decodeSize + 16, D_00201C58, 1168, 0);
            if (!self->codec.decodeMemory) return 43;
            self->codec.decodeBuffer = (char *)(((unsigned int)self->codec.decodeMemory + 15) & ~15);
        }
    }
    self->codec.sampleCount = self->header.sampleCount;
    return result;
}
