/* Close__19ApeZipDirectoryNode -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the zip directory: closes the open file if there is one, closes
 * the stream, frees the cached entries of every hash bucket and frees the
 * buffer of the node.
 * The results of closing the open file and the stream are dropped.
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

typedef struct ZipEntry {
    int offset;                     /* 0x0 */
    char name[0x100];               /* 0x4 */
    struct ZipEntry *next;          /* 0x104 */
} ZipEntry;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x4];
    ApeStream *stream;              /* 0x4 */
    void *buffer;                   /* 0x8 */
    char pad_0C[0x6C];
    void *cur;                      /* 0x78 */
    char pad_7C[0x124];
    ZipEntry *buckets[128];         /* 0x1A0 */
} ApeZipDirectoryNode;

extern char CloseCurFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

int Close__19ApeZipDirectoryNode(ApeZipDirectoryNode *self)
{
    int i;

    if (self->cur != 0) {
        CloseCurFile__19ApeZipDirectoryNode(self);
    }
    self->stream->vtable->close((char *)self->stream + self->stream->vtable->closeDelta);
    for (i = 0; i < 128; i++) {
        ZipEntry *entry = self->buckets[i];

        while (entry != 0) {
            ZipEntry *next = entry->next;

            entry->next = 0;
            _Free__6ApeMemPv10ApeMemPool(entry, 0);
            entry = next;
        }
    }
    _Free__6ApeMemPv10ApeMemPool(self->buffer, 0);
    self->buffer = 0;
    return 1;
}
