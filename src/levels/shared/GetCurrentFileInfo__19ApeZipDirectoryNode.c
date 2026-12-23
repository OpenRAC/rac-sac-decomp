/* GetCurrentFileInfo__19ApeZipDirectoryNode -- 836 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the central directory header of the current entry: the fixed fields,
 * then the file name, the extra field and the comment. Records whether the
 * entry is valid and returns the status.
 */

typedef struct ApeZIPTime {
    unsigned char sec;
    unsigned char min;
    unsigned char hour;
    unsigned char day;
    unsigned char month;
    unsigned short year;            /* 0x6 */
} ApeZIPTime;

struct ApeStream;

typedef struct StreamVtbl {
    char pad_00[0x18];
    short readDelta;                /* 0x18 */
    unsigned int (*read)(void *self, void *buffer, unsigned int size, void *completed); /* 0x1C */
    char pad_20[0x8];
    short seekDelta;                /* 0x28 */
    int (*seek)(void *self, long long offset, int whence); /* 0x2C */
} StreamVtbl;

typedef struct ApeStream {
    char pad_00[0x110];
    const StreamVtbl *vtbl;         /* 0x110 */
} ApeStream;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x4];
    ApeStream *stream;              /* 0x04 */
    char pad_08[0x10];
    unsigned int startOffset;       /* 0x18 */
    int fileIndex;                  /* 0x1C */
    unsigned int entryOffset;       /* 0x20 */
    int entryValid;                 /* 0x24 */
    char pad_28[0xC];
    unsigned int version;           /* 0x34 */
    unsigned int versionNeeded;     /* 0x38 */
    unsigned int flags;             /* 0x3C */
    unsigned int method;            /* 0x40 */
    unsigned int dosDate;           /* 0x44 */
    unsigned int crc;               /* 0x48 */
    unsigned int compressedSize;    /* 0x4C */
    unsigned int size;              /* 0x50 */
    unsigned int nameSize;          /* 0x54 */
    unsigned int extraSize;         /* 0x58 */
    unsigned int commentSize;       /* 0x5C */
    unsigned int diskStart;         /* 0x60 */
    unsigned int internalAttr;      /* 0x64 */
    unsigned int externalAttr;      /* 0x68 */
    ApeZIPTime time;                /* 0x6C */
    unsigned int localOffset;       /* 0x74 */
    void *cur;                      /* 0x78 */
    char name[0x100];               /* 0x7C */
    char extra[0x10];               /* 0x17C */
    char comment[0x10];             /* 0x18C */
} ApeZipDirectoryNode;

extern int GetLong__19ApeZipDirectoryNodeRUi(ApeZipDirectoryNode *self, unsigned int *out);
extern int GetShort__19ApeZipDirectoryNodeRUi(ApeZipDirectoryNode *self, unsigned int *out);
extern void DosDateToTmuDate__19ApeZipDirectoryNodeUiR10ApeZIPTime(ApeZipDirectoryNode *self,
                                                                  unsigned int date, ApeZIPTime *out);

static __inline__ unsigned int Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? *a : *b;
}

static __inline__ int Seek(ApeStream *stream, long long offset, int whence)
{
    return stream->vtbl->seek((char *)stream + stream->vtbl->seekDelta, offset, whence);
}

static __inline__ unsigned int Read(ApeStream *stream, void *buffer, unsigned int size)
{
    return stream->vtbl->read((char *)stream + stream->vtbl->readDelta, buffer, size, 0);
}

signed char GetCurrentFileInfo__19ApeZipDirectoryNode(ApeZipDirectoryNode *self)
{
    unsigned int magic;
    int result = 1;
    int skip;

    Seek(self->stream, self->entryOffset + self->startOffset, 0);
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &magic) != 1) {
        result = 0;
    } else if (magic != 0x02014B50) {
        result = -102;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->version) != 1) {
        result = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->versionNeeded) != 1) {
        result = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->flags) != 1) {
        result = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->method) != 1) {
        result = 0;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &self->dosDate) != 1) {
        result = 0;
    }
    DosDateToTmuDate__19ApeZipDirectoryNodeUiR10ApeZIPTime(self, self->dosDate, &self->time);
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &self->crc) != 1) {
        result = 0;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &self->compressedSize) != 1) {
        result = 0;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &self->size) != 1) {
        result = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->nameSize) != 1) {
        result = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->extraSize) != 1) {
        result = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->commentSize) != 1) {
        result = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->diskStart) != 1) {
        result = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->internalAttr) != 1) {
        result = 0;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &self->externalAttr) != 1) {
        result = 0;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &self->localOffset) != 1) {
        result = 0;
    }

    skip = self->nameSize;
    if (result == 1 && self->nameSize != 0) {
        char *name = self->name;
        unsigned int size = 255;

        size = Min(&self->nameSize, &size);
        if (Read(self->stream, name, size) != size) {
            result = 0;
        }
        name[size] = 0;
        skip = self->nameSize - size;
    }

    if (result == 1) {
        unsigned int size = 16;

        size = Min(&self->extraSize, &size);
        if (skip != 0) {
            Seek(self->stream, skip, 1);
        }
        if (self->extraSize != 0) {
            if (Read(self->stream, self->extra, size) != size) {
                result = 0;
            }
        }
        skip = self->extraSize - size;
    } else {
        skip += self->extraSize;
    }

    if (result == 1) {
        /* The size of the extra field, not of the comment, limits this read. */
        unsigned int size = 16;

        size = Min(&self->extraSize, &size);
        if (skip != 0) {
            Seek(self->stream, skip, 1);
        }
        if (self->commentSize != 0) {
            if (Read(self->stream, self->comment, size) != size) {
                result = 0;
            }
        }
    }
    self->entryValid = result == 1;
    return result;
}
