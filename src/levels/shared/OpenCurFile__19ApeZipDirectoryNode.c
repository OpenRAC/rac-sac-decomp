/* OpenCurFile__19ApeZipDirectoryNode -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the current file of the archive for reading: checks its local header, makes the read state
 * with its buffer, starts the decompressor unless the file is stored, and points at the first byte
 * of its data. Returns 1, or a negative code when the header is wrong or there is no memory.
 * Follows unzOpenCurrentFile of minizip 1.01e (contrib/minizip/unzip.c of zlib 1.2.3), Copyright
 * (C) 1998-2005 Gilles Vollant (zlib licence); altered for the classes of the game. As there, a test
 * for an unknown method sets the error code, which nothing reads afterwards, so such a file is opened
 * too.
 * The compiler removed that test: in the retail code only the order shows it, because the store in
 * front of it stays in front of the loads behind it.
 * As in the retail code, the memory function is also called for a read state that was not made.
 */

typedef struct ApeFile ApeFile;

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
    ApeFile *file;              /* 0x04 */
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

extern signed char CheckCurFileCoherencyHeader__19ApeZipDirectoryNodeRUiN21(ApeZipDirectoryNode *self,
    unsigned int *variableSize, unsigned int *extraOffset, unsigned int *extraSize);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);
extern void *apeZipMalloc__FPvUiUi(void *context, unsigned int count, unsigned int size);
extern void apeZipFree__FPvT0(void *context, void *allocation);
extern int inflateInit2_(ZStream *stream, int windowBits, const char *version, int streamSize);
/* The version of zlib, "1.2.3". */
extern const char D_FE_00130578[];

int OpenCurFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self)
{
    unsigned int variableSize;
    unsigned int extraOffset;
    unsigned int extraSize;
    int status = 1;
    ZipCurFile *cur;
    int stored;

    if (CheckCurFileCoherencyHeader__19ApeZipDirectoryNodeRUiN21(self, &variableSize, &extraOffset, &extraSize) != 1) {
        return -0x66;
    }
    cur = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ZipCurFile), 0, 16);
    if (cur == 0) {
        _Free__6ApeMemPv10ApeMemPool(cur, 0);
        return -0x67;
    }
    cur->buffer = _Alloc__6ApeMemUi10ApeMemPooli(self->bufferSize, 0, 16);
    cur->extraOffset = extraOffset;
    cur->extraSize = extraSize;
    cur->extraPosition = 0;
    if (cur->buffer == 0) {
        _Free__6ApeMemPv10ApeMemPool(cur, 0);
        return -0x67;
    }
    cur->streamInitialized = 0;
    if (self->method != 0 && self->method != 8) {
        status = -0x66;
    }
    stored = self->method == 0;
    cur->expectedCrc = self->crc;
    cur->crc = 0;
    cur->method = self->method;
    cur->file = self->file;
    cur->archiveOffset = self->archiveOffset;
    cur->stream.total_out = 0;
    if (!stored) {
        cur->stream.zalloc = apeZipMalloc__FPvUiUi;
        cur->stream.zfree = apeZipFree__FPvT0;
        cur->stream.opaque = 0;
        status = inflateInit2_(&cur->stream, -15, D_FE_00130578, sizeof(ZStream));
        if (status == 0) {
            cur->streamInitialized = 1;
        }
    }
    cur->compressedLeft = self->compressedSize;
    cur->uncompressedLeft = self->uncompressedSize;
    cur->position = self->headerOffset + 0x1E + variableSize;
    cur->stream.avail_in = 0;
    cur->offset = 0;
    self->cur = cur;
    return 1;
}
