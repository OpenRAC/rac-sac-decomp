/* SearchCentralDir__19ApeZipDirectoryNodeb -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the last 64 KB of the archive backwards for the end-of-central-
 * directory signature and returns its position, or 0 when there is none. An
 * encrypted archive ends in a 4-byte key that is applied to every word tested.
 */

typedef struct ApeFile ApeFile;

typedef struct ApeFileVtable {
    char pad_00[0x10];
    short closeDelta;               /* 0x10 */
    short pad_12;
    int (*close)(void *self);       /* 0x14 */
    short readDelta;                /* 0x18 */
    short pad_1A;
    int (*read)(void *self, void *buffer, int size, int unk);   /* 0x1C */
    char pad_20[0x8];
    short seekDelta;                /* 0x28 */
    short pad_2A;
    unsigned int (*seek)(void *self, long long offset, int origin); /* 0x2C */
} ApeFileVtable;

struct ApeFile {
    char pad_000[0x110];
    const ApeFileVtable *vtable;    /* 0x110 */
};

typedef struct ApeZipDirectoryNode {
    unsigned int key;               /* 0x00 */
    ApeFile *file;                  /* 0x04 */
} ApeZipDirectoryNode;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

static __inline__ unsigned int Seek(ApeFile *file, long long offset, int origin)
{
    return file->vtable->seek((char *)file + file->vtable->seekDelta, offset, origin);
}

static __inline__ int Read(ApeFile *file, void *buffer, int size)
{
    return file->vtable->read((char *)file + file->vtable->readDelta, buffer, size, 0);
}

unsigned int SearchCentralDir__19ApeZipDirectoryNodeb(ApeZipDirectoryNode *self, int encrypted)
{
    unsigned char *buffer;
    unsigned int fileSize;
    unsigned int backRead;
    unsigned int maxBack = 0xFFFF;
    unsigned int found = 0;

    fileSize = Seek(self->file, 0, 2);
    if (encrypted) {
        fileSize -= 4;
        Seek(self->file, fileSize, 0);
        Read(self->file, &self->key, 4);
    }
    if (maxBack > fileSize) {
        maxBack = fileSize;
    }

    buffer = _Alloc__6ApeMemUi10ApeMemPooli(0x404, 0, 16);
    backRead = 4;
    while (backRead < maxBack) {
        unsigned int readPos;
        unsigned int readSize;
        int i;

        if (backRead + 0x400 > maxBack) {
            backRead = maxBack;
        } else {
            backRead += 0x400;
        }
        readPos = fileSize - backRead;
        readSize = 0x404 < fileSize - readPos ? 0x404 : fileSize - readPos;
        Seek(self->file, readPos, 0);
        if (Read(self->file, buffer, readSize) != readSize) {
            break;
        }

        for (i = (int)readSize - 3; i-- > 0;) {
            unsigned int *word = 0;

            if (encrypted) {
                word = (unsigned int *)(buffer + i);
                *word ^= self->key;
            }
            if (buffer[i] == 'P' && buffer[i + 1] == 'K' && buffer[i + 2] == 5 && buffer[i + 3] == 6) {
                found = readPos + i;
                break;
            }
            if (encrypted) {
                *word ^= self->key;
            }
        }
        if (found != 0) {
            break;
        }
    }
    _Free__6ApeMemPv10ApeMemPool(buffer, 0);
    return found;
}
