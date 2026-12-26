/* func_00166CF8 -- 708 bytes.
 *
 * Opens raw sound data as the caller describes it. Makes the object's own
 * description the current one and fills it with the format, the channels, the
 * frequency, the file size, the length in samples and the size of one sample
 * for all channels. Only the formats 1 to 5 and 8 are accepted, others return
 * 25. Returns 0 or the error of the file.
 * The number of entries is set to 0 at the start and again at the end; the
 * retail code does this too.
 *
 * The formats 9 and 10 are two cases with the same statements.
 * The compiler joins the two bodies after it has given out the registers, so the
 * retail code holds the statements once. With one common body the compiler does
 * not keep the number 1 in a register over the call, as the retail code does.
 */

struct Description {
    char name[0x100];           /* 0x000 */
    int format;                 /* 0x100 */
    int channels;               /* 0x104 */
    int frequency;              /* 0x108 */
    unsigned int lengthBytes;   /* 0x10C */
    unsigned int length;        /* 0x110 */
    unsigned int blockAlign;    /* 0x114 */
    int loopStart;              /* 0x118 */
    int loopEnd;                /* 0x11C */
    unsigned int mode;          /* 0x120 */
    unsigned int speakers;      /* 0x124 */
};                              /* 0x128 */

struct Info {
    int size;                   /* 0x00 */
    unsigned int length;        /* 0x04 */
    unsigned int fileOffset;    /* 0x08 */
    int channels;               /* 0x0C */
    int frequency;              /* 0x10 */
    int format;                 /* 0x14 */
};

class System;

class File {
public:
    char pad_000[0x194];        /* the table of methods follows at 0x194 */

    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int getSize(unsigned int *size);
};

extern "C" {
extern System *D_001B7E50;
extern int func_00152420(int format, int *bits);
extern int func_00168900(File *file, int offset, unsigned int origin);
}

/* Turns a number of bytes into a number of samples. */
static inline int SamplesFromBytes(unsigned int bytes, unsigned int *samples, int channels, int format)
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

/* Turns a number of samples into a number of bytes for all channels. */
static inline int BytesFromSamples(unsigned int samples, unsigned int *bytes, int channels, int format)
{
    int bits = 0;

    func_00152420(format, &bits);
    if (bits) {
        *bytes = (unsigned long long)samples * bits / 8;
    } else {
        switch (format) {
        case 6:
            *bytes = (samples + 13) / 14 * 8;
            break;
        case 7:
            *bytes = (samples + 63) / 64 * 36;
            break;
        case 8:
            *bytes = (samples + 27) / 28 * 16;
            break;
        case 9:
            *bytes = samples;
            return 0;
        case 10:
            *bytes = samples;
            return 0;
        case 0:
            *bytes = 0;
            break;
        default:
            return 25;
        }
    }
    *bytes *= channels;
    return 0;
}

class Codec {
public:
    int func_00166CF8(unsigned int mode, Info *info);

    char pad_000[0x14];
    System *system;             /* 0x014 */
    int unk_18;
    int count;                  /* 0x01C */
    Description *description;   /* 0x020 */
    char pad_024[0x20];
    int type;                   /* 0x044 */
    char pad_048[0x70];
    int dataOffset;             /* 0x0B8 */
    char pad_0BC[0xC];
    unsigned int flags;         /* 0x0C8 */
    char pad_0CC[0x2C];
    int unk_F8;                 /* 0x0F8 */
    File *file;                 /* 0x0FC */
    int unk_100;
    Description ownDescription; /* 0x104 */
};

int Codec::func_00166CF8(unsigned int mode, Info *info)
{
    int result;

    D_001B7E50 = system;
    unk_F8 = 0;
    count = 0;
    description = 0;
    type = 19;
    result = func_00168900(file, 0, 0);
    if (result) return result;
    description = &ownDescription;
    if (info->format != 8 && (info->format < 1 || info->format > 5)) return 25;
    result = file->getSize(&description->lengthBytes);
    if (result) return result;
    dataOffset = 0;
    if (info->length) flags |= 0x10;
    description->format = info->format;
    description->channels = info->channels;
    description->frequency = info->frequency;
    SamplesFromBytes(info->length, &description->length, info->channels, info->format);
    BytesFromSamples(1, &description->blockAlign, info->channels, info->format);
    count = 0;
    return result;
}
