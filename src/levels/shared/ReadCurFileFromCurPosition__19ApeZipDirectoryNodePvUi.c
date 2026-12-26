/* ReadCurFileFromCurPosition__19ApeZipDirectoryNodePvUi -- 972 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the next bytes of the current file of the archive into a buffer. Fills the read
 * buffer from the archive when it runs empty, then copies the bytes of a stored file, or
 * takes a compressed one apart. Keeps the checksum and the numbers of bytes left up to
 * date. Returns 0 when the archive gives fewer bytes than asked, or a negative code when
 * no file is open. A read of a stored file returns 1.
 */

typedef struct ZStream {
    unsigned char *next_in;     /* 0x00 */
    unsigned int avail_in;      /* 0x04 */
    long total_in;              /* 0x08 */
    unsigned char *next_out;    /* 0x10 */
    unsigned int avail_out;     /* 0x14 */
    long total_out;             /* 0x18 */
    const char *msg;            /* 0x20 */
    void *state;                /* 0x24 */
    void *zalloc;               /* 0x28 */
    void *zfree;                /* 0x2C */
    void *opaque;               /* 0x30 */
    int data_type;
    long adler;
    long reserved;
} ZStream;

typedef struct VMethod {
    short delta;
    short index;
    unsigned int (*func)();
} VMethod;

typedef struct ApeFile {
    char pad_00[0x110];
    const VMethod *vtbl;        /* 0x110 */
} ApeFile;

typedef struct ZipCurFile {
    void *buffer;               /* 0x00 */
    ZStream stream;             /* 0x08 */
    unsigned int position;      /* 0x50 */
    unsigned int offset;        /* 0x54 */
    int streamInitialized;      /* 0x58 */
    unsigned int extraOffset;   /* 0x5C */
    unsigned int extraSize;     /* 0x60 */
    unsigned int extraPosition; /* 0x64 */
    unsigned int crc;           /* 0x68 */
    unsigned int expectedCrc;   /* 0x6C */
    unsigned int compressedLeft;    /* 0x70 */
    unsigned int uncompressedLeft;  /* 0x74 */
    ApeFile *file;              /* 0x78 */
    unsigned int method;        /* 0x7C */
    unsigned int archiveOffset; /* 0x80 */
} ZipCurFile;

typedef struct ApeZipDirectoryNode {
    int unk_00;
    void *file;                 /* 0x04 */
    int unk_08;
    unsigned int bufferSize;    /* 0x0C */
    int unk_10[2];
    unsigned int archiveOffset; /* 0x18 */
    char pad_1C[0x24];
    unsigned int method;        /* 0x40 */
    unsigned int date;
    unsigned int crc;           /* 0x48 */
    unsigned int compressedSize;    /* 0x4C */
    unsigned int uncompressedSize;  /* 0x50 */
    char pad_54[0x20];
    unsigned int headerOffset;  /* 0x74 */
    ZipCurFile *cur;            /* 0x78 */
} ApeZipDirectoryNode;

extern int inflate(ZStream *stream, int flush);
extern unsigned long crc32(unsigned long crc, const unsigned char *data, unsigned int size);

static __inline__ void Seek(ApeFile *file, unsigned long offset, int origin)
{
    file->vtbl[5].func((char *)file + file->vtbl[5].delta, offset, origin);
}

static __inline__ unsigned int Read(ApeFile *file, void *data, unsigned int size, int flags)
{
    return file->vtbl[3].func((char *)file + file->vtbl[3].delta, data, size, flags);
}

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

int ReadCurFileFromCurPosition__19ApeZipDirectoryNodePvUi(ApeZipDirectoryNode *self, void *data, unsigned int size)
{
    int status = 1;
    unsigned int total = 0;

    if (self->cur->buffer == 0) {
        return -0x64;
    }
    if (size == 0) {
        return 0;
    }
    self->cur->stream.next_out = data;
    self->cur->stream.avail_out = size;
    if (size > self->cur->uncompressedLeft) {
        self->cur->stream.avail_out = self->cur->uncompressedLeft;
    }
    if (self->cur->method == 0) {
        while (self->cur->stream.avail_out > 0) {
            unsigned int count;
            unsigned int i;

            if (self->cur->stream.avail_in == 0 && self->cur->compressedLeft > 0) {
                unsigned int wanted = self->bufferSize;
                unsigned int got;

                if (self->cur->compressedLeft < wanted) {
                    wanted = self->cur->compressedLeft;
                }
                if (wanted == 0) {
                    return 0;
                }
                Seek(self->cur->file, self->cur->position + self->cur->archiveOffset, 0);
                got = Read(self->cur->file, self->cur->buffer, wanted, 0);
                if (got != wanted) {
                    return 0;
                }
                self->cur->position += got;
                self->cur->compressedLeft -= got;
                self->cur->stream.next_in = self->cur->buffer;
                self->cur->stream.avail_in = got;
            }
            if (self->cur->stream.avail_out < self->cur->stream.avail_in) {
                count = self->cur->stream.avail_out;
            } else {
                count = self->cur->stream.avail_in;
            }

            for (i = 0; i < count; i++) {
                self->cur->stream.next_out[i] = self->cur->stream.next_in[i];
            }
            self->cur->crc = crc32(self->cur->crc, self->cur->stream.next_out, count);
            self->cur->uncompressedLeft -= count;
            self->cur->stream.avail_in -= count;
            self->cur->stream.avail_out -= count;
            self->cur->stream.next_out += count;
            self->cur->stream.next_in += count;
            self->cur->stream.total_out += count;
            total += count;
        }
    } else {
        while (self->cur->stream.avail_out > 0) {
            unsigned long before;
            unsigned char *out;
            unsigned int count;

            if (self->cur->stream.avail_in == 0 && self->cur->compressedLeft > 0) {
                unsigned int wanted = Min(self->bufferSize, self->cur->compressedLeft);
                unsigned int got;

                if (wanted == 0) {
                    return 0;
                }
                Seek(self->cur->file, self->cur->position + self->cur->archiveOffset, 0);
                got = Read(self->cur->file, self->cur->buffer, wanted, 0);
                if (got != wanted) {
                    return 0;
                }
                self->cur->position += got;
                self->cur->compressedLeft -= got;
                self->cur->stream.next_in = self->cur->buffer;
                self->cur->stream.avail_in = got;
            }
            before = self->cur->stream.total_out;
            out = self->cur->stream.next_out;
            status = inflate(&self->cur->stream, 2);
            count = self->cur->stream.total_out - before;
            self->cur->crc = crc32(self->cur->crc, out, count);
            self->cur->uncompressedLeft -= count;
            total += count;
            if (status == 1) {
                return total;
            }
            if (status != 0) {
                break;
            }
        }
    }
    if (status == 0) {
        return total;
    }
    return status;
}
