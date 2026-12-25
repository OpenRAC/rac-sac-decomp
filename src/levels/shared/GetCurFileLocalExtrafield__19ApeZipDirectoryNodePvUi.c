/* GetCurFileLocalExtrafield__19ApeZipDirectoryNodePvUi -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the rest of the local extra field of the open file. Without a
 * buffer it returns the size that is left; otherwise it seeks to the field,
 * reads all that is left and returns the size limited to the length of the
 * buffer, or 0 on failure.
 * The result of the seek is dropped. The read asks for the whole rest even
 * when the buffer is shorter.
 */

typedef struct ApeStreamVtable {
    char pad_00[0x10];
    short closeDelta;               /* 0x10 */
    short closeIndex;               /* 0x12 */
    int (*close)(void *self);       /* 0x14 */
    short readDelta;                /* 0x18 */
    short readIndex;                /* 0x1A */
    unsigned int (*read)(void *self, void *buf, unsigned int size, void *completed); /* 0x1C */
    char pad_20[0x8];
    short seekDelta;                /* 0x28 */
    short seekIndex;                /* 0x2A */
    int (*seek)(void *self, unsigned long long pos, int origin); /* 0x2C */
} ApeStreamVtable;

typedef struct ApeStream {
    char pad_00[0x110];
    ApeStreamVtable *vtable;        /* 0x110 */
} ApeStream;

typedef struct ZipCurFile {
    char pad_00[0x5C];
    unsigned int extraOffset;       /* 0x5C */
    unsigned int extraSize;         /* 0x60 */
    unsigned int extraPos;          /* 0x64 */
    char pad_68[0x10];
    ApeStream *stream;              /* 0x78 */
} ZipCurFile;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x78];
    ZipCurFile *cur;                /* 0x78 */
} ApeZipDirectoryNode;

int GetCurFileLocalExtrafield__19ApeZipDirectoryNodePvUi(ApeZipDirectoryNode *self, void *buf,
                                                         unsigned int len)
{
    ZipCurFile *cur = self->cur;
    unsigned int left = cur->extraSize - cur->extraPos;
    unsigned int size;
    ApeStream *stream;
    ApeStream *reader;

    if (buf == 0) {
        return left;
    }
    size = left < len ? left : len;
    if (size == 0) {
        return 0;
    }
    stream = cur->stream;
    stream->vtable->seek((char *)stream + stream->vtable->seekDelta,
                         cur->extraOffset + cur->extraPos, 0);
    reader = self->cur->stream;
    if (reader->vtable->read((char *)reader + reader->vtable->readDelta, buf, left, 0) != left) {
        return 0;
    }
    return size;
}
