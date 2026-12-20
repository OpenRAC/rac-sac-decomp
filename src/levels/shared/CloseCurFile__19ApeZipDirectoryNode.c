/* CloseCurFile__19ApeZipDirectoryNode -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the open file of the zip directory: checks that a fully read file
 * consumed its expected size, frees the read buffer, ends the inflate stream
 * if one was started and frees the file state.
 */

typedef struct ZipCurFile {
    void *buffer;               /* 0x0 */
    char pad_04[0x4];
    char stream[0x50];          /* 0x8 */
    int streamInitialized;      /* 0x58 */
    char pad_5C[0xC];
    unsigned int crc;           /* 0x68 */
    unsigned int expectedCrc;   /* 0x6C */
    char pad_70[0x4];
    unsigned int remaining;     /* 0x74 */
} ZipCurFile;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x78];
    ZipCurFile *cur;            /* 0x78 */
} ApeZipDirectoryNode;

extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);
extern int inflateEnd(void *stream);

char CloseCurFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self)
{
    int ok = 1;

    if (self->cur == 0) {
        return 0;
    }
    if (self->cur->remaining == 0) {
        if (self->cur->crc != self->cur->expectedCrc) {
            ok = 0;
        }
    }
    _Free__6ApeMemPv10ApeMemPool(self->cur->buffer, 0);
    self->cur->buffer = 0;
    if (self->cur->streamInitialized) {
        inflateEnd(self->cur->stream);
    }
    self->cur->streamInitialized = 0;
    _Free__6ApeMemPv10ApeMemPool(self->cur, 0);
    self->cur = 0;
    return ok;
}
