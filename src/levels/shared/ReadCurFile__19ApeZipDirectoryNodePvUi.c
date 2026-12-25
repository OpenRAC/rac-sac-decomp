/* ReadCurFile__19ApeZipDirectoryNodePvUi -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads from the current file of the zip directory. When the read position lies
 * ahead of the inflated data, the bytes in between are first read into a scratch
 * buffer, which is allocated on its first use.
 * The byte counts of the skipping reads are not used.
 */

typedef struct ZipCurFile {
    char pad_00[0x54];
    unsigned int position;      /* 0x54 */
} ZipCurFile;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x8];
    void *skipBuffer;           /* 0x08 */
    unsigned int skipBufferSize; /* 0x0C */
    char pad_10[0x68];
    ZipCurFile *cur;            /* 0x78 */
} ApeZipDirectoryNode;

extern long long TellCurFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);
extern int ReadCurFileFromCurPosition__19ApeZipDirectoryNodePvUi(ApeZipDirectoryNode *self, void *buffer, unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

int ReadCurFile__19ApeZipDirectoryNodePvUi(ApeZipDirectoryNode *self, void *buffer, unsigned int size)
{
    unsigned int current = TellCurFile__19ApeZipDirectoryNode(self);
    int bytesRead;

    if (current < self->cur->position) {
        unsigned int skip;

        if (self->skipBuffer == 0) {
            self->skipBuffer = _Alloc__6ApeMemUi10ApeMemPooli(self->skipBufferSize, 0, 0x10);
        }
        skip = self->cur->position - current;
        while (skip != 0) {
            unsigned int chunk = self->skipBufferSize < skip ? self->skipBufferSize : skip;

            ReadCurFileFromCurPosition__19ApeZipDirectoryNodePvUi(self, self->skipBuffer, chunk);
            skip -= chunk;
        }
    }
    bytesRead = ReadCurFileFromCurPosition__19ApeZipDirectoryNodePvUi(self, buffer, size);
    self->cur->position += bytesRead;
    return bytesRead;
}
