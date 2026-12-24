/* func_001674E0 -- 128 bytes.
 *
 * A function of the boot executable at 0x001674E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object from the address of its state at 0x1C, a null pointer staying
 * null, and moves its file to a position in its data. The position is in bytes when
 * the unit is 8; otherwise it is scaled by the length in bytes over the length
 * in samples. Returns the result of the seek.
 */

typedef struct System System;
typedef struct File File;

typedef struct Format {
    char name[0x100];       /* 0x000 */
    int type;               /* 0x100 */
    int channels;           /* 0x104 */
    int frequency;          /* 0x108 */
    unsigned int lengthBytes; /* 0x10C */
    unsigned int length;    /* 0x110 */
    int blockAlign;         /* 0x114 */
    int unk_118[4];
} Format;                   /* 0x128 */

typedef struct Codec {
    char pad_000[0x14];
    System *system;         /* 0x014 */
    int unk_18;
    int count;              /* 0x01C, the callbacks receive this address */
    Format *format;         /* 0x020 */
    char pad_024[0x20];
    int type;               /* 0x044 */
    char pad_048[0x70];
    int dataOffset;         /* 0x0B8 */
    char pad_0BC[0x3C];
    int unk_F8;             /* 0x0F8 */
    File *file;             /* 0x0FC */
    int unk_100;
    Format ownFormat;       /* 0x104 */
} Codec;

extern int func_00168900(File *file, int position, int origin);

/* The object that holds the given state, or 0 without a state. */
static __inline__ Codec *GetCodec(int *state)
{
    return state ? (Codec *)((char *)state - 28) : 0;
}

static __inline__ int SetPosition(Codec *self, int subsound, unsigned int position, unsigned int unit)
{
    int offset;

    if (unit == 8) {
        offset = position;
    } else {
        offset = (unsigned long long)position * self->format->lengthBytes / self->format->length;
    }
    return func_00168900(self->file, self->dataOffset + offset, 0);
}

int func_001674E0(int *state, int subsound, unsigned int position, unsigned int unit)
{
    return SetPosition(GetCodec(state), subsound, position, unit);
}
