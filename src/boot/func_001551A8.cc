/* func_001551A8 -- 10260 bytes.
 *
 * Creates a sound from a file, from memory or from user functions. Checks the
 * mode bits and the extra information, makes the file object and opens it,
 * tries every codec until one accepts the data, and then builds one of three
 * kinds of sound: a play list without data, a stream with its small sample
 * that is filled during playback (and one shared stream for the sounds inside
 * it), or samples that are read or pointed to at once. Adds the sound to the
 * list of the system and gives it a name from a tag or from the end of the
 * path when the codec found none. Returns 0 or an error number.
 *
 * The library was written in C++: a codec is a plugin and a codec state, and a
 * conversion of a codec pointer to its state tests the pointer for null, except
 * in the methods of the codec itself, as the retail code does.
 *
 * In SamplesFromBytes the formats 9 and 10 are two cases with the same
 * statements. The compiler joins the two bodies after it has given out the
 * registers, so the retail code holds the statements once. The registers show
 * that there were two: with one common body the length and the format change
 * places in the first copy of this function.
 *
 * ReadTags takes its variable by reference: the retail code loads the variable
 * again from the stack for this one call.
 *
 * The retail code also repeats itself, and the source keeps that: the stream
 * gets its system twice; the functions of a callback file are cleared before
 * they are set; the size of the extra information and the four file functions
 * are tested a second time; a count is tested for 0 before a loop that tests it
 * again; the file and the codec are tested for null again before they or a
 * failed sound are released; the last test of the result can only find 0 or 22;
 * and a rejected codec kind and the codec after a failed sample are set to 0
 * although nothing reads them afterwards.
 */

#define OFFSET_OF(type, member) ((int)&((type *)0)->member)

struct Link {
    void setOwner(void *it) { owner = it; }
    void addBefore(Link *head)
    {
        previous = head->previous;
        next = head;
        head->previous = this;
        previous->next = this;
    }
    void addAfter(Link *head)
    {
        next = head->next;
        previous = head;
        next->previous = this;
        previous->next = this;
    }
    struct Link *next;          /* 0x0 */
    struct Link *previous;      /* 0x4 */
    void *owner;                /* 0x8 */
};

struct Description {
    char name[0x100];
    int format;                 /* 0x100 */
    int channels;               /* 0x104 */
    int rate;                   /* 0x108 */
    unsigned int byteLength;    /* 0x10C */
    unsigned int length;        /* 0x110 */
    unsigned int blockSize;     /* 0x114 */
    int rangeStart;             /* 0x118 */
    int rangeEnd;               /* 0x11C */
    unsigned int mode;          /* 0x120 */
    unsigned int layout;        /* 0x124 */
};                  /* 0x128 */

struct ExtraInfo {
    int has(int offset) { return size > offset; }

    int size;                   /* 0x00 */
    unsigned int length;        /* 0x04 */
    unsigned int offset;        /* 0x08 */
    int channels;               /* 0x0C */
    int rate;                   /* 0x10 */
    int format;                 /* 0x14 */
    unsigned int bufferLength;  /* 0x18 */
    int firstPart;              /* 0x1C */
    int partCount;              /* 0x20 */
    int *included;              /* 0x24 */
    int includedCount;          /* 0x28 */
    void *readFunction;         /* 0x2C */
    int (*positionFunction)(...);   /* 0x30 */
    char pad_34[8];
    int unk_3C;                 /* 0x3C */
    char pad_40[4];
    void *userData;             /* 0x44 */
    int type;                   /* 0x48 */
    void *openFile;             /* 0x4C */
    void *closeFile;            /* 0x50 */
    void *readFile;             /* 0x54 */
    void *seekFile;             /* 0x58 */
    int layout;                 /* 0x5C */
    char pad_60[4];
    unsigned int position;      /* 0x64 */
    unsigned int positionUnit;  /* 0x68 */
};                    /* 0x6C */

extern "C" void *func_001848AC(void *destination, int value, unsigned int size);

struct System;
struct Sound;
struct Codec;

struct SoundState {
    SoundState();
    System *system;             /* 0x00 */
    char pad_04[0x44];
    int part;                   /* 0x48 */
    char pad_4C[0x7C];
};                   /* 0xC8 */

struct SoundBase {
    Link link;                  /* 0x000 */
    char pad_00C[4];
    int type;                   /* 0x010 */
    int format;                 /* 0x014 */
    unsigned int mode;          /* 0x018 */
    char *name;                 /* 0x01C */
    char pad_020[4];
    unsigned int length;        /* 0x024 */
    unsigned int byteLength;    /* 0x028 */
    int rangeStart;             /* 0x02C */
    unsigned int rangeLength;   /* 0x030 */
    char pad_034[8];
    Codec *codec;               /* 0x03C */
    int channels;               /* 0x040 */
    char pad_044[4];
    float rate;                 /* 0x048 */
    char pad_04C[8];
    unsigned int layout;        /* 0x054 */
    char pad_058[0xC];
    float nearest;              /* 0x064 */
    float farthest;             /* 0x068 */
    char pad_06C[0x14];
    Sound **parts;              /* 0x080 */
    Sound *shared;              /* 0x084 */
    int partCount;              /* 0x088 */
    int readyCount;             /* 0x08C */
    Sound *parent;              /* 0x090 */
    int part;                   /* 0x094 */
    char pad_098[0xC];
    int pieceCount;             /* 0x0A4 */
    Sound *pieces[16];          /* 0x0A8 */
    char pad_0E8[4];
    void *userData;             /* 0x0EC */
    char pad_0F0[4];
    System *system;             /* 0x0F4 */
    char pad_0F8[0x10];
    int unk_108;                /* 0x108 */
    int unk_10C;                /* 0x10C */
    char pad_110[0xC];
    void *group;                /* 0x11C */
    char pad_120[4];
    void *readFunction;         /* 0x124 */
    int (*positionFunction)(...);  /* 0x128 */
    Sound *master;              /* 0x12C */
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int release(int freeThis);
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int select(int first, int count);
    virtual int v23();
    virtual int v24();
    virtual int v25();
    virtual int v26();
    virtual int v27();
    virtual int v28();
    virtual int v29();
    virtual int v30();
    virtual int v31();
    virtual int setGroup(void *group);
    virtual int v33();
    virtual int v34();
    virtual int v35();
    virtual int v36();
    virtual int v37();
    virtual int v38();
    virtual int v39();
    virtual int v40();
    virtual int v41();
    virtual int v42();
    virtual int setRange(int start, int startUnit, int end, int endUnit);
    virtual int v44();
    virtual int v45();
    virtual int v46();
    virtual int v47();
    virtual int v48();
    virtual int v49();
    virtual int v50();
    virtual int v51();
    virtual int v52();
    virtual int setMemory(const char *data);
    virtual int v54();
    virtual int v55();
    virtual int v56();
    virtual int v57();
    virtual int v58();
    virtual int v59();
};

struct Sound : public SoundBase {
    char pad_134[4];
    Link streamLink;            /* 0x138 */
    SoundState *state;          /* 0x144 */
    Sound *sample;              /* 0x148 */
    char pad_14C[4];
    unsigned int blockLength;   /* 0x150 */
    char pad_154[4];
    unsigned int position;      /* 0x158 */
};                              /* 0x15C */

struct File {
    char pad_000[0x10];
    unsigned int size;          /* 0x010 */
    char pad_014[0x10];
    int kind;                   /* 0x024 */
    char pad_028[0x134];
    unsigned int blockSize;     /* 0x15C */
    char pad_160[4];
    unsigned int offset;        /* 0x164 */
    char pad_168[0x1C];
    unsigned int flags;         /* 0x184 */
    System *system;             /* 0x188 */
    char *buffer;               /* 0x18C */
    char pad_190[4];
    File();
    virtual int f1();
    virtual int f2();
    virtual int f3();
    virtual int getSize(unsigned int *size);
};

struct MemoryFile : public File {
    MemoryFile() { kind = 1; }
    virtual int getSize(unsigned int *size);
    char pad_198[12];
};

struct UserFile : public File {
    UserFile() {}
    virtual int getSize(unsigned int *size);
    char pad_198[8];
};

struct DiscFile : public File {
    DiscFile() { kind = 5; }
    virtual int getSize(unsigned int *size);
    char pad_198[8];
};

struct CallbackFile : public File {
    CallbackFile()
    {
        unk_1AC = 0;
        unk_1B0 = 0;
        openFile = 0;
        closeFile = 0;
        readFile = 0;
        seekFile = 0;
        kind = 0;
    }
    virtual int getSize(unsigned int *size);
    char pad_198[4];
    void *openFile;             /* 0x19C */
    void *closeFile;            /* 0x1A0 */
    void *readFile;             /* 0x1A4 */
    void *seekFile;             /* 0x1A8 */
    int unk_1AC;                /* 0x1AC */
    int unk_1B0;                /* 0x1B0 */
};                         /* 0x1B4 */

struct CodecState {
    int partCount;              /* 0x00 */
    Description *description;   /* 0x04 */
    char pad_08[4];
    File *file;                 /* 0x0C */
    unsigned int fileSize;      /* 0x10 */
};

struct Plugin {
    char pad_000[0x10];
    System *system;             /* 0x010 */
    char pad_014[4];
    virtual int release();
};

struct Codec : public Plugin, public CodecState {
    int func_00163C58();
    int restart()
    {
        bufferUsed = 0;
        if (buffer) func_001848AC(buffer, 0, bufferSize);
        if (reset) return reset(this);
        return 0;
    }
    int checkPoint()
    {
        if (!canPoint) return 44;
        return canPoint(this);
    }

    char pad_030[0x14];
    int type;                   /* 0x044 */
    char pad_048[8];
    int isStream;               /* 0x050 */
    char pad_054[4];
    int (*open)(CodecState *state, unsigned int mode, ExtraInfo *info);             /* 0x058 */
    char pad_05C[0x14];
    int (*soundCreated)(CodecState *state, int index, Sound *sound);                /* 0x070 */
    int (*getDescription)(CodecState *state, int index, Description *description);  /* 0x074 */
    char pad_078[0x20];
    int (*reset)(CodecState *state);                                                /* 0x098 */
    int (*canPoint)(CodecState *state);                                             /* 0x09C */
    char pad_0A0[0x18];
    unsigned int headerSize;    /* 0x0B8 */
    char pad_0BC[0xC];
    unsigned int flags;         /* 0x0C8 */
    unsigned int blockSize;     /* 0x0CC */
    char pad_0D0[8];
    void *buffer;               /* 0x0D8 */
    char pad_0DC[8];
    unsigned int bufferSize;    /* 0x0E4 */
    unsigned int bufferUsed;    /* 0x0E8 */
    char pad_0EC[4];
    unsigned int mode;          /* 0x0F0 */
    unsigned int firstMode;     /* 0x0F4 */
    void *tags;                 /* 0x0F8 */
    File *file;                 /* 0x0FC */
    int isInterleaved;          /* 0x100 */
};

struct CodecKind {
    char pad_00[0x40];
    int type;                   /* 0x40 */
};

struct Tag {
    int type;                   /* 0x00 */
    int dataType;               /* 0x04 */
    char *name;                 /* 0x08 */
    char *data;                 /* 0x0C */
    unsigned int size;          /* 0x10 */
};

struct System {
    int func_001551A8(const char *name, unsigned int mode, ExtraInfo *info, int unk, Sound **out);

    char pad_000[0x20];
    Link sounds;                /* 0x020 */
    char pad_02C[0x4D8];
    int maxChannels;            /* 0x504 */
    char pad_508[0x1F4];
    float distanceScale;        /* 0x6FC */
    char pad_700[0xC];
    void *plugins;              /* 0x70C */
    char pad_710[0x144];
    int streamTime;             /* 0x854 */
    char pad_858[0xD4];
    void *mainGroup;            /* 0x92C */
    char pad_930[0x4C];
    unsigned int fileBuffer;    /* 0x97C */
    int fileBufferUnit;         /* 0x980 */
    char pad_984[0x370];
    Link streams;               /* 0xCF4 */
    char pad_D00[0x134];
    void *streamLock;           /* 0xE34 */
};

struct GlobalState {
    int unk_00;
    void *pool;                 /* 0x04 */
};

extern GlobalState *D_001B7E50;
extern void *D_001B7E8C;
extern void *D_001B8048;
extern const char D_002015C0[];
extern const char D_002015D8[];
extern const char D_002015E0[];
extern "C" {
extern unsigned int func_00115718(float value);
extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0014EBA0(Sound *sound, unsigned int offset, unsigned int length, unsigned int *read);
extern int func_00151BE8(Sound *sound, int part, int immediate);
extern int func_00152170(unsigned int samples, unsigned int *bytes, int channels, int format);
extern int func_001522D0(unsigned int bytes, unsigned int *samples, int channels, int format);
extern int func_00152420(int format, int *bits);
extern int func_00152F60(Sound *sound, int value);
extern int func_001532B0(const char *text);
extern char *func_001532E8(char *to, const char *from);
extern char *func_00153328(char *to, const char *from, int count);
extern int func_00154BD0(System *self, unsigned int mode, const Description *description, Sound **out);
extern int func_0015B920(System *self, int *countA, int *countB, int *countC);
extern int func_00163250(Codec *codec, int index, unsigned int position, int unit);
extern int func_00167810(File *file, const char *name, unsigned int length, int isWide, int unk);
extern int func_00167A40(File *file);
extern int func_00168AA8(File *file, unsigned int size, char *buffer);
extern int func_00169648(File *file, unsigned int offset);
extern int func_0016A1F0(void *list, const char *name, int index, Tag *tag);
extern int func_0016A590(void *list, int type, const char *name, const void *data, unsigned int size, int dataType,
                         int isUnique);
extern int func_0016D0C8(void *plugins, CodecKind *kind, Codec **codec);
extern int func_0016D6F0(void *plugins, int *count);
extern int func_0016D7C8(void *plugins, int index, unsigned int *id);
extern int func_0016D8E8(void *plugins, unsigned int id, CodecKind **kind);
extern int func_0016FE50(Sound *sound, unsigned int position, int unit);
extern int func_00170230(Sound *sound);
extern int func_001704A0(const void *text);
extern char *func_00170518(char *to, const char *from, int count);
extern void *memcpy(void *destination, const void *source, unsigned int size);
}

struct List : public Sound {
    List();
    virtual int v7();
};

struct Stream : public Sound {
    Stream();
    virtual int v7();
};

typedef unsigned int size_t;
inline void *operator new(size_t, void *memory) throw() { return memory; }

/* Turns a number of bytes into a number of samples. */
static __inline__ int SamplesFromBytes(unsigned int bytes, unsigned int *samples, int channels, int format)
{
    int bits = 0;

    if (!channels) return 37;
    func_00152420(format, &bits);
    if (bits) {
        *samples = (unsigned long long)bytes * 8 / bits;
    } else {
        switch (format) {
        case 6:
            *samples = bytes * 14 / 8;
            break;
        case 7:
            *samples = bytes * 64 / 36;
            break;
        case 8:
            *samples = bytes * 28 / 16;
            break;
        case 9:
            *samples = bytes;
            return 0;
        case 10:
            *samples = bytes;
            return 0;
        case 0:
            *samples = 0;
            break;
        default:
            return 25;
        }
    }
    *samples /= channels;
    return 0;
}

static __inline__ void SetFileFunctions(CallbackFile *file, void *open, void *close, void *read, void *seek)
{
    if (!open || !close || !read || !seek) {
        open = 0;
        close = 0;
        read = 0;
        seek = 0;
    }
    file->openFile = open;
    file->closeFile = close;
    file->readFile = read;
    file->seekFile = seek;
}

static __inline__ int ReadTags(Codec *&codec)
{
    return codec->func_00163C58();
}

static __inline__ void ReleaseCodec(Codec *codec)
{
    codec->release();
}

static __inline__ void ReleaseSound(Sound *sound)
{
    sound->release(1);
}

int System::func_001551A8(const char *name, unsigned int mode, ExtraInfo *info, int unk, Sound **out)
{
    Description main;
    char buffer[0x4000 + 32];
    unsigned int firstMode = mode;
    Sound **parts = 0;
    int partCount;
    Codec *codec = 0;
    int maxChannels = 0;
    char *aligned = 0;
    File *file;
    Sound *sound;
    int kinds;
    int result;
    int i;

    if (!out) return 37;
    if (!(mode & 0x10000)) *out = 0;
    if (info && info->size != sizeof(ExtraInfo)) return 37;

    if (mode & 0x80) {
        mode &= 0xFFFFFEFF;
        mode &= 0xFFFFFDFF;
    } else if (mode & 0x200) {
        mode &= 0xFFFFFEFF;
    }
    if (mode & 8) mode &= 0xFBC3FFFF;
    if (mode & 0x43C0000) mode |= 0x10;
    if (!(mode & 0x40)) {
        int countA;
        int countB;

        func_0015B920(this, &countA, &countB, 0);
        if (!((mode & 0x10) ? countB : countA)) {
            mode &= 0xFFFFFFDF;
            mode |= 0x40;
        }
    }
    if (mode & 0x1400) {
        if (!info || !info->format || info->channels <= 0 || !info->rate) return 37;
    }

    if (mode & 0x10000800) {
        file = new (func_00138058(D_001B7E50->pool, 0x1A4, D_002015C0, 0x868, 0, 0)) MemoryFile;
        if (!file) return 43;
        file->blockSize = 0;
    } else if (mode & 0x400) {
        file = new (func_00138058(D_001B7E50->pool, 0x1A0, D_002015C0, 0x871, 0, 0)) UserFile;
        if (!file) return 43;
        mode &= 0xFFFFEFFF;
    } else if (info && info->openFile && info->closeFile && info->readFile && info->seekFile) {
        CallbackFile *callbackFile = new (func_00138058(D_001B7E50->pool, 0x1B4, D_002015C0, 0x87D, 0, 0)) CallbackFile;

        if (!callbackFile) return 43;
        SetFileFunctions(callbackFile, info->openFile, info->closeFile, info->readFile, info->seekFile);
        file = callbackFile;
    } else if (D_001B8048) {
        file = new (func_00138058(D_001B7E50->pool, 0x1B4, D_002015C0, 0x88D, 0, 0)) CallbackFile;
        if (!file) return 43;
    } else {
        file = new (func_00138058(D_001B7E50->pool, 0x1A0, D_002015C0, 0x8C1, 0, 0)) DiscFile;
        if (!file) return 43;
    }

    file->system = this;
    if ((mode & 0x80) && file->blockSize && file->blockSize <= 0x4000) {
        aligned = (char *)(((unsigned int)buffer + 31) & ~31);
        file->buffer = aligned;
    }
    if (mode & 0x80) file->flags |= 0x800;

    result = func_00167810(file, name, info ? info->length : 0, (mode & 0x1000000) != 0, info ? info->unk_3C : 0);
    if (result) {
        func_00138FD8(D_001B7E50->pool, file, D_002015C0, 0x8E6, 0);
        return result;
    }
    result = func_00169648(file, info ? info->offset : 0);
    if (result) return result;

    result = func_0016D6F0(this->plugins, &kinds);
    if (result) return result;
    for (i = 0; i < kinds; i++) {
        unsigned int id;
        CodecKind *kind;

        if (func_0016D7C8(this->plugins, i, &id)) continue;
        if (func_0016D8E8(this->plugins, id, &kind)) continue;
        if (info && info->has(OFFSET_OF(ExtraInfo, type)) && info->type && !(mode & 0x400) && kind->type != info->type) continue;
        if (mode & 0x1000) {
            if (kind->type != 16) {
                kind = 0;
                continue;
            }
        } else if (mode & 0x400) {
            if (kind->type != 19) {
                kind = 0;
                continue;
            }
        } else if (kind->type == 16 || kind->type == 19) {
            kind = 0;
            continue;
        }
        result = func_0016D0C8(this->plugins, kind, &codec);
        if (result) {
            if (result == 43) return result;
            continue;
        }

        codec->file = file;
        codec->mode = mode;
        codec->firstMode = firstMode;
        codec->CodecState::file = file;
        codec->fileSize = file->size;
        codec->system = this;
        codec->flags |= 1;
        result = codec->open(codec, mode, info);
        if (!result) {
            mode = codec->mode;
            result = codec->getDescription(codec, 0, &main);
            if (result) return result;
            if (mode & 0x400) {
                main.format = info->format;
                main.rate = info->rate;
                main.channels = info->channels;
                result = SamplesFromBytes(info->length, &main.length, main.channels, main.format);
                if (result) return result;
                codec->description->blockSize = 1;
                main.blockSize = 1;
            } else if (mode & 0x1000) {
                unsigned int length;

                file->getSize(&length);
                main.format = codec->description->format = info->format;
                main.channels = codec->description->channels = info->channels;
                main.rate = codec->description->rate = info->rate;
                result = SamplesFromBytes(length, &main.length, info->channels, info->format);
                if (result) return result;
            }
            maxChannels = main.channels;
            codec->blockSize = main.blockSize;
            if (codec->partCount && (mode & 0x80)) {
                for (i = 0; i < codec->partCount; i++) {
                    Description part;

                    result = codec->getDescription(codec, i, &part);
                    if (result) return result;
                    if (part.channels > maxChannels) {
                        maxChannels = part.channels;
                        codec->blockSize = part.blockSize;
                    }
                }
            }
            break;
        }

        codec->file = 0;
        codec->tags = 0;
        ReleaseCodec(codec);
        codec = 0;
        if (result != 25 && result != 22) {
            if (file) {
                func_00167A40(file);
                func_00138FD8(D_001B7E50->pool, file, D_002015C0, 0x9B7, 0);
            }
            return result;
        }
    }

    if (!codec) {
        if (file) {
            func_00167A40(file);
            func_00138FD8(D_001B7E50->pool, file, D_002015C0, 0x9C7, 0);
        }
        return 25;
    }

    if (info && info->partCount)
        partCount = info->partCount;
    else
        partCount = codec->partCount;
    ReadTags(codec);
    if (partCount > 0) {
        parts = (Sound **)func_00139130(D_001B7E50->pool, partCount * sizeof(Sound *), D_002015C0, 0x9E5, 0);
        if (!parts) return 43;
    }
    result = codec->getDescription(codec, 0, &main);
    if (result) return result;
    if (main.channels > this->maxChannels) return 76;
    if (codec->isStream && !(mode & 0x100)) mode |= 0x80;

    if (codec->type == 15) {
        Sound *list;

        if (mode & 0x10000) {
            list = *out;
        } else {
            list = new (func_00139130(D_001B7E50->pool, 0x144, D_002015C0, 0xA11, 0)) List;
            if (!list) return 43;
        }
        if (!list->name && !(mode & 0x8000000)) {
            list->name = (char *)func_00139130(D_001B7E50->pool, 0x100, D_002015C0, 0xA1A, 0);
            if (!list->name) return 43;
        }
        list->system = this;
        list->readFunction = info ? info->readFunction : 0;
        list->positionFunction = info ? info->positionFunction : 0;
        list->master = list;
        list->type = codec->type;
        list->codec = codec;
        list->nearest = this->distanceScale;
        list->farthest = this->distanceScale * 10000.0f;
        list->part = -1;
        list->parts = 0;
        list->partCount = 0;
        list->userData = info ? info->userData : 0;
        *out = list;
    } else if (mode & 0x80) {
        unsigned int streamMode = mode & 0xFFFFFDFF;
        unsigned int block = 0;
        Sound *sample = 0;
        Sound *stream;
        Description ring;

        if (mode & 0x10000) {
            stream = *out;
        } else {
            stream = new (func_00139130(D_001B7E50->pool, 0x15C, D_002015C0, 0xA43, 0)) Stream;
            if (!stream) {
                if (parts) func_00138FD8(D_001B7E50->pool, parts, D_002015C0, 0xA48, 0);
                ReleaseCodec(codec);
                return 43;
            }
        }
        if (!stream->name && !(mode & 0x8000000)) {
            stream->name = (char *)func_00139130(D_001B7E50->pool, 0x100, D_002015C0, 0xA51, 0);
            if (!stream->name) {
                if (parts) func_00138FD8(D_001B7E50->pool, parts, D_002015C0, 0xA56, 0);
                ReleaseCodec(codec);
                return 43;
            }
        }
        stream->parts = parts;
        stream->partCount = partCount;
        stream->codec = codec;
        stream->system = this;

        if (!(codec->flags & 0x20)) {
            unsigned int length;
            int k;

            SamplesFromBytes(codec->blockSize, &block, maxChannels, main.format);
            length = info ? info->bufferLength : 0;
            if (!length) {
                length = this->streamTime;
                length *= main.rate;
                length /= 1000;
            }
            if (!block) block = length;
            if (block < 0x100) {
                if (!block) block = 1;
                block = (block + 0xFF) / block * block;
            }
            length = length / block * block;
            if (length <= block) length = block * 2;
            streamMode &= 0xFFFFFFFE;
            streamMode &= 0xFFFFFFFB;
            streamMode &= 0xEFFFFFFF;
            streamMode |= 2;
            memcpy(&ring, &main, sizeof(ring));
            if (info && info->layout) {
                if (info->layout == 1)
                    ring.layout = 0x10000000;
                else if (info->layout == 2)
                    ring.layout = 0x20000000;
                else if (info->layout == 3)
                    ring.layout = 0x40000000;
            }
            ring.length = length;
            ring.channels = maxChannels;
            ring.rangeStart = 0;
            ring.rangeEnd = length - 1;
            result = func_00154BD0(this, streamMode, &ring, &sample);
            if (result) {
                if (!(stream->mode & 0x10000)) ReleaseSound(stream);
                return result;
            }
            sample->readFunction = info ? info->readFunction : 0;
            sample->positionFunction = info ? info->positionFunction : 0;
            sample->userData = info ? info->userData : 0;
            sample->master = stream;
            sample->codec = codec;
            if (sample->pieceCount) {
                for (k = 0; k < sample->pieceCount; k++) sample->pieces[k]->codec = codec;
            }
        }

        stream->sample = sample;
        stream->part = 0;
        stream->length = main.length;
        stream->byteLength = main.byteLength;
        stream->rate = main.rate;
        stream->mode = (streamMode | 0x20080) & 0xFFFFFFFD;
        stream->format = main.format;
        stream->channels = maxChannels;
        stream->system = this;
        stream->readFunction = info ? info->readFunction : 0;
        stream->positionFunction = info ? info->positionFunction : 0;
        stream->master = stream;
        stream->blockLength = block;
        stream->type = codec->type;
        stream->nearest = this->distanceScale;
        stream->farthest = this->distanceScale * 10000.0f;
        stream->userData = info ? info->userData : 0;
        if (stream->name) func_001532E8(stream->name, main.name);
        if (sample) {
            if (info) {
                if (info->layout) {
                    if (info->layout == 1)
                        sample->layout = 0x10000000;
                    else if (info->layout == 2)
                        sample->layout = 0x20000000;
                    else if (info->layout == 3)
                        sample->layout = 0x40000000;
                } else {
                    sample->layout = main.layout;
                }
            } else {
                sample->layout = main.layout;
            }
            stream->mode &= 0xFFFFFF87;
            stream->mode |= sample->mode & 0x78;
        }
        if ((main.mode & 1) || (mode & 1))
            stream->mode |= 1;
        else if ((main.mode & 2) || (mode & 2))
            stream->mode |= 2;
        else
            stream->mode |= 1;
        stream->setRange(main.rangeStart, 2, main.rangeEnd, 2);
        if (!stream->group) {
            result = stream->setGroup(this->mainGroup);
            if (result) return result;
        }

        stream->state = new (func_00139130(D_001B7E50->pool, sizeof(SoundState), D_002015C0, 0xB19, 0)) SoundState;
        if (!stream->state) {
            if (!(stream->mode & 0x10000)) ReleaseSound(stream);
            return 43;
        }
        stream->state->system = this;
        func_0014A258(this->streamLock);
        stream->streamLink.setOwner(stream);
        stream->streamLink.addBefore(&this->streams);
        func_0014A2C0(this->streamLock);

        if (partCount > 0 && !(mode & 0x400)) {
            Sound *shared = new (func_00139130(D_001B7E50->pool, 0x15C, D_002015C0, 0xB32, 0)) Stream;
            if (!shared) {
                if (!(stream->mode & 0x10000)) ReleaseSound(stream);
                return 43;
            }
            if (partCount > 1) stream->shared = shared;
            if (!(mode & 0x8000000)) {
                shared->name = (char *)func_00139130(D_001B7E50->pool, 0x100, D_002015C0, 0xB43, 0);
                if (!shared->name) {
                    if (!(stream->mode & 0x10000)) ReleaseSound(stream);
                    return 43;
                }
            }
            shared->system = this;
            shared->sample = sample;
            shared->codec = codec;
            shared->part = 0;
            shared->state = stream->state;
            shared->mode = stream->mode;
            shared->type = stream->type;
            shared->unk_108 = stream->unk_108;
            shared->nearest = this->distanceScale;
            shared->farthest = this->distanceScale * 10000.0f;
            shared->blockLength = block;
            shared->parent = stream;
            if (partCount > 1) shared->shared = shared;
            if (!shared->group) {
                result = shared->setGroup(this->mainGroup);
                if (result) return result;
            }
            for (i = 0; i < partCount; i++) {
                parts[i] = shared;
                if (i < codec->partCount) {
                    Description part;

                    result = codec->getDescription(codec, i, &part);
                    if (result) return result;
                    if (shared->name) func_001532E8(shared->name, part.name);
                    shared->part = i;
                    shared->format = part.format;
                    shared->channels = part.channels;
                    shared->rate = part.rate;
                    shared->layout = part.layout;
                    shared->rangeStart = part.rangeStart;
                    shared->rangeLength = part.rangeEnd - part.rangeStart + 1;
                    shared->length = part.length;
                    shared->byteLength = part.byteLength;
                    shared->setRange(part.rangeStart, 2, part.rangeEnd, 2);
                    if (codec->soundCreated) {
                        result = codec->soundCreated(codec, i, shared);
                        if (result) return result;
                    }
                }
                stream->readyCount++;
            }
            if (codec->partCount && shared->shared) func_00151BE8(shared, 0, 0);
            if (stream->type == 5 && !(mode & 0x8000000) && (!info || !info->firstPart))
                stream->select(0, partCount);
        } else if (codec->soundCreated) {
            result = codec->soundCreated(codec, 0, stream);
            if (result) return result;
        }

        if (info) {
            switch (info->positionUnit) {
            case 0:
            case 2:
                break;
            case 4:
                func_001522D0(info->position, &info->position, stream->channels, stream->format);
                info->positionUnit = 2;
                break;
            case 1:
                info->position = func_00115718((float)info->position / 1000.0f * stream->rate);
                info->positionUnit = 2;
                break;
            default:
                return 37;
            }
        }

        if (info && info->firstPart && stream->parts) {
            Sound *part;

            if (info->firstPart < 0 || info->firstPart >= stream->partCount) {
                if (!(stream->mode & 0x10000)) ReleaseSound(stream);
                return 37;
            }
            stream->part = info->firstPart;
            stream->state->part = info->firstPart;
            part = stream->parts[stream->part];
            if (part) {
                part->part = info->firstPart;
                part->state->part = info->firstPart;
                if (part->shared) {
                    result = func_00151BE8(part, info->firstPart, 0);
                    if (result) {
                        if (!(stream->mode & 0x10000)) ReleaseSound(stream);
                        return result;
                    }
                }
                stream->position = info->position;
                result = func_0016FE50(part, info->position, 2);
                if (result) {
                    if (!(stream->mode & 0x10000)) ReleaseSound(stream);
                    return result;
                }
            }
        } else {
            stream->position = info ? info->position : 0;
            result = func_0016FE50(stream, info ? info->position : 0, 2);
            if (result) {
                if (!(stream->mode & 0x10000)) ReleaseSound(stream);
                return result;
            }
        }

        if (!(mode & 0x2000) && !(codec->flags & 0x20)) {
            result = func_00170230(stream);
            if (result) {
                if (!(stream->mode & 0x10000)) ReleaseSound(stream);
                return result;
            }
        }

        if (!(mode & 0x400) && !(codec->flags & 0x20) && codec->type != 10 && codec->type != 21 &&
            codec->type != 17 && codec->type != 12 && codec->type != 11) {
            unsigned int bytes = 0;

            if (this->fileBufferUnit == 8) {
                bytes = this->fileBuffer;
            } else {
                unsigned int size = this->fileBuffer;
                unsigned int samples = size;

                if (this->fileBufferUnit == 1)
                    samples = size * func_00115718(stream->rate) / 1000;
                else if (this->fileBufferUnit == 4)
                    func_001522D0(size, &samples, stream->channels, stream->format);
                if (stream->length == 0xFFFFFFFF || file->size == 0xFFFFFFFF) {
                    func_00152170(samples, &bytes, stream->channels, stream->format);
                } else {
                    float ratio;

                    if (stream->byteLength)
                        ratio = (float)stream->byteLength / (float)stream->length;
                    else
                        ratio = (float)file->size / (float)stream->length;
                    bytes = func_00115718((float)samples * ratio);
                }
            }
            result = func_00168AA8(file, bytes, aligned);
            if (result) {
                if (!(stream->mode & 0x10000)) ReleaseSound(stream);
                return result;
            }
        }
        *out = stream;
    } else {
        Sound *parent = 0;
        Sound *sample = 0;
        int isCoded = 0;

        if (partCount > 0) {
            if (mode & 0x10000) {
                parent = *out;
            } else {
                parent = new (func_00139130(D_001B7E50->pool, 0x144, D_002015C0, 0xC79, 0)) List;
                if (!parent) return 43;
            }
            if (!parent->name && !(mode & 0x8000000)) {
                parent->name = (char *)func_00139130(D_001B7E50->pool, 0x100, D_002015C0, 0xC82, 0);
                if (!parent->name) return 43;
            }
            parent->system = this;
            parent->readFunction = info ? info->readFunction : 0;
            parent->positionFunction = info ? info->positionFunction : 0;
            parent->master = parent;
            parent->type = codec->type;
            parent->codec = codec;
            parent->nearest = this->distanceScale;
            parent->farthest = this->distanceScale * 10000.0f;
            parent->part = -1;
            parent->parts = parts;
            parent->partCount = partCount;
            parent->userData = info ? info->userData : 0;
            parent->mode = mode;
            parent->rate = main.rate;
        }

        for (i = 0; i < (partCount ? partCount : 1) && i < (partCount ? codec->partCount : 1); i++) {
            Description part;
            unsigned int partMode = mode;

            result = codec->getDescription(codec, i, &part);
            if (result) return result;
            if (!partCount && (mode & 0x10000))
                sample = *out;
            else
                sample = 0;
            if (partCount > 0 && info && info->included) {
                int found = 0;
                int k;

                for (k = 0; k < info->includedCount; k++) {
                    if (info->included[k] == i) {
                        found = 1;
                        break;
                    }
                }
                if (!found) continue;
            }
            if (info && info->layout) {
                if (info->layout == 1)
                    part.layout = 0x10000000;
                else if (info->layout == 2)
                    part.layout = 0x20000000;
                else if (info->layout == 3)
                    part.layout = 0x40000000;
            }
            if (mode & 0x200) {
                if (part.format == 10 || part.format == 7 || part.format == 9) {
                    isCoded = 1;
                } else {
                    partMode = mode & 0xFFFFFDFF;
                    if (parent) parent->mode &= 0xFFFFFDFF;
                }
            }
            if (!isCoded && (mode & 0x10000000)) {
                result = codec->checkPoint();
                if (result) return result;
            }
            result = func_00154BD0(this, partMode, &part, &sample);
            if (result) {
                if (parent) {
                    ReleaseSound(parent);
                    codec = 0;
                } else if (codec) {
                    ReleaseCodec(codec);
                }
                return result;
            }
            sample->part = i;
            sample->parent = parent;
            sample->type = codec->type;
            sample->codec = codec;
            sample->nearest = this->distanceScale;
            sample->farthest = this->distanceScale * 10000.0f;
            sample->userData = info ? info->userData : 0;
            if (sample->pieceCount) {
                int k;

                for (k = 0; k < sample->pieceCount; k++) {
                    sample->pieces[k]->codec = codec;
                    sample->pieces[k]->part = sample->part;
                }
            }
            if (!sample->group) {
                result = sample->setGroup(this->mainGroup);
                if (result) return result;
            }
            if (!partCount && !i) {
                sample->readFunction = info ? info->readFunction : 0;
                sample->positionFunction = info ? info->positionFunction : 0;
                sample->master = sample;
            }
            if (codec->soundCreated) {
                result = codec->soundCreated(codec, i, sample);
                if (result) return result;
            }
            result = codec->restart();
            if (result) return result;
            if ((part.mode & 0x200) || (partMode & 0x200)) {
                result = func_00163250(codec, i, 0, 8);
                if (result) return result;
            } else {
                result = func_00163250(codec, i, 0, 2);
                if (result) return result;
            }
            if (sample->positionFunction) {
                if (partCount > 0)
                    parent->positionFunction(parent, i, 0, 2);
                else
                    sample->positionFunction(sample, 0, 0, 2);
            }

            if (partMode & 0x10000000) {
                if (codec->isInterleaved && sample->pieceCount) {
                    unsigned int step = 0;
                    int k;

                    func_00152170(sample->length / sample->pieceCount, &step, sample->channels, sample->format);
                    for (k = 0; k < sample->pieceCount; k++) {
                        result = sample->pieces[k]->setMemory(name + codec->file->offset + step * k);
                        if (result) {
                            if (parent) {
                                ReleaseSound(sample);
                                ReleaseSound(parent);
                            } else if (codec) {
                                ReleaseSound(sample);
                            }
                            return result;
                        }
                    }
                } else {
                    result = sample->setMemory(name + codec->file->offset);
                    if (result) {
                        if (parent) {
                            ReleaseSound(sample);
                            ReleaseSound(parent);
                        } else if (codec) {
                            ReleaseSound(sample);
                        }
                        return result;
                    }
                }
            } else if (!(partMode & 0x2000)) {
                unsigned int length;
                unsigned int done;

                if ((part.mode & 0x200) || (partMode & 0x200)) {
                    length = part.byteLength;
                    if (codec->type != 8 && codec->type != 22) length -= codec->headerSize;
                } else {
                    length = part.length;
                }
                result = func_0014EBA0(sample, 0, length, &done);
                if (result && result != 22) {
                    if (!(sample->mode & 0x10000)) {
                        if (parent) {
                            ReleaseSound(sample);
                            ReleaseSound(parent);
                        } else if (codec) {
                            ReleaseSound(sample);
                        }
                    }
                    return result;
                }
                if (length != done && sample->rangeLength == sample->length) sample->rangeLength = done;
                result = func_00152F60(sample, 0);
                if (result && result != 22) return result;
            }
            if (partCount > 0) {
                parts[i] = sample;
                parent->readyCount++;
            }
        }

        if (!(mode & 0x2000) && !(codec->type == 6 && partCount > 0 && info && info->included)) {
            if (file) {
                func_00167A40(file);
                func_00138FD8(D_001B7E50->pool, file, D_002015C0, 0xDCA, 0);
            }
            codec->file = 0;
        }
        if (partCount > 0)
            *out = parent;
        else
            *out = sample;
    }

    sound = *out;
    func_0014A258(D_001B7E8C);
    sound->link.addAfter(&this->sounds);
    func_0014A2C0(D_001B7E8C);
    if (result && result != 22) {
        if (!(mode & 0x10000)) *out = 0;
        return result;
    }

    if (sound->name && (((mode & 0x1000000) && !*(short *)sound->name) || !*sound->name)) {
        int isUnnamed = 1;

        if (codec->tags) {
            Tag tag;

            if (!func_0016A1F0(codec->tags, D_002015D8, 0, &tag)) {
                func_00153328(sound->name, tag.data, 0x100);
                isUnnamed = 0;
                func_0016A590(codec->tags, tag.type, D_002015D8, tag.data, tag.size, tag.dataType, 1);
            } else if (!func_0016A1F0(codec->tags, D_002015E0, 0, &tag)) {
                func_00153328(sound->name, tag.data, 0x100);
                isUnnamed = 0;
                func_0016A590(codec->tags, tag.type, D_002015E0, tag.data, tag.size, tag.dataType, 1);
            }
        }
        if (isUnnamed && !(mode & 0x10000800) && name) {
            if (mode & 0x1000000) {
                for (i = func_001704A0(name); i >= 0; i--) {
                    if (((const short *)name)[i] == '\\' || ((const short *)name)[i] == '/') {
                        i++;
                        break;
                    }
                }
                if (i < 0) i = 0;
                func_00170518(sound->name, name + i * 2, 0x80);
            } else {
                for (i = func_001532B0(name); i >= 0; i--) {
                    if (name[i] == '\\' || name[i] == '/') {
                        i++;
                        break;
                    }
                }
                func_00153328(sound->name, name + (i < 0 ? 0 : i), 0x100);
            }
        }
    }
    if (!unk) sound->unk_10C = 0;
    return 0;
}
