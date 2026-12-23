/* CheckCurFileCoherencyHeader__19ApeZipDirectoryNodeRUiN21 -- 724 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the local header of the current file and checks it against the central
 * directory entry. Returns the size of the variable part of the header and the
 * position and size of its extra field; the result is 1 when all is well.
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
    char pad_00[0x4];
    ApeFile *file;                  /* 0x04 */
    char pad_08[0x10];
    unsigned int bytesBefore;       /* 0x18 */
    char pad_1C[0x24];
    unsigned int method;            /* 0x40 */
    char pad_44[0x4];
    unsigned int crc;               /* 0x48 */
    unsigned int compressedSize;    /* 0x4C */
    unsigned int uncompressedSize;  /* 0x50 */
    unsigned int nameSize;          /* 0x54 */
    char pad_58[0x1C];
    unsigned int headerOffset;      /* 0x74 */
} ApeZipDirectoryNode;

extern char GetLong__19ApeZipDirectoryNodeRUi(ApeZipDirectoryNode *self, unsigned int *out);
extern char GetShort__19ApeZipDirectoryNodeRUi(ApeZipDirectoryNode *self, unsigned int *out);

static __inline__ unsigned int Seek(ApeFile *file, long long offset, int origin)
{
    return file->vtable->seek((char *)file + file->vtable->seekDelta, offset, origin);
}

signed char CheckCurFileCoherencyHeader__19ApeZipDirectoryNodeRUiN21(ApeZipDirectoryNode *self,
    unsigned int *variableSize, unsigned int *extraOffset, unsigned int *extraSize)
{
    unsigned int signature;
    unsigned int value;
    unsigned int flags;
    unsigned int nameSize;
    unsigned int localExtraSize;
    int status = 1;

    *variableSize = 0;
    *extraOffset = 0;
    *extraSize = 0;

    Seek(self->file, self->headerOffset + self->bytesBefore, 0);
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &signature) != 1) {
        status = 0;
    } else if (signature != 0x04034B50) {
        status = -0x66;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &value) != 1) {
        status = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &flags) != 1) {
        status = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &value) != 1) {
        status = 0;
    } else if (status == 1 && value != self->method) {
        status = -0x66;
    }
    if (status == 1 && self->method != 0 && self->method != 8) {
        status = -0x66;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &value) != 1) {
        status = 0;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &value) != 1) {
        status = 0;
    } else if (status == 1 && value != self->crc && (flags & 8) == 0) {
        status = -0x66;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &value) != 1) {
        status = 0;
    } else if (status == 1 && value != self->compressedSize && (flags & 8) == 0) {
        status = -0x66;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &value) != 1) {
        status = 0;
    } else if (status == 1 && value != self->uncompressedSize && (flags & 8) == 0) {
        status = -0x66;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &nameSize) != 1) {
        status = 0;
    } else if (status == 1 && nameSize != self->nameSize) {
        status = -0x66;
    }
    *variableSize += nameSize;
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &localExtraSize) != 1) {
        status = 0;
    }
    *extraOffset = self->headerOffset + 0x1E + nameSize;
    *extraSize = localExtraSize;
    *variableSize += localExtraSize;
    return status;
}
