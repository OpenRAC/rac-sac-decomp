/* func_00167160 -- 348 bytes.
 *
 * A function of the boot executable at 0x00167160; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens a sound file with a 48-byte header. Goes to the start of the file,
 * reads the header and compares its first three bytes with D_00201E00. Reverses
 * the byte order of the frequency and of the data size and fills in the format:
 * type 8, one channel, the length in samples as 28 for every 16 bytes. Returns
 * 0, the error of a failed call, or 25 when the first bytes differ. The count is
 * set to 0 at the start and again at the end, as in the retail code.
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

typedef struct Header {
    char id[4];             /* 0x00 */
    int unk_04[2];
    unsigned int size;      /* 0x0C */
    unsigned int frequency; /* 0x10 */
    int unk_14[7];
} Header;                   /* 0x30 */

extern System *D_001B7E50;
extern const char D_00201E00[];
extern int func_001534B8(const char *a, const char *b, int count);
extern int func_001682C0(File *file, void *buffer, unsigned int size, unsigned int count, unsigned int *read);
extern int func_00168900(File *file, int position, int origin);

#define SWAP_BYTES(x) \
    (((x) << 24) | (((x) & 0xFF00) << 8) | (((x) & 0xFF0000) >> 8) | ((x) >> 24))

int func_00167160(Codec *self)
{
    Header header;
    int result;

    D_001B7E50 = self->system;
    self->unk_F8 = 0;
    self->count = 0;
    self->format = 0;
    self->type = 23;
    result = func_00168900(self->file, 0, 0);
    if (result) return result;
    result = func_001682C0(self->file, &header, 1, sizeof(Header), 0);
    if (result) return result;
    if (func_001534B8(header.id, D_00201E00, 3)) return 25;
    header.frequency = SWAP_BYTES(header.frequency);
    header.size = SWAP_BYTES(header.size);
    self->dataOffset = sizeof(Header);
    self->format = &self->ownFormat;
    self->format->type = 8;
    self->format->channels = 1;
    self->format->frequency = header.frequency;
    self->format->lengthBytes = header.size;
    self->format->length = self->format->lengthBytes * 28 / 16;
    self->format->blockAlign = self->format->channels * 16;
    self->count = 0;
    return 0;
}
