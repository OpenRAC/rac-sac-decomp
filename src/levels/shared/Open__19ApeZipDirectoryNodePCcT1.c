/* Open__19ApeZipDirectoryNodePCcT1 -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens an archive and reads its end-of-central-directory record. A valid
 * archive gets its file cache built and its mount path stored; returns 1 on
 * success and 0 on failure.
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
    char pad_08[0x8];
    unsigned int numFiles;          /* 0x10 */
    unsigned int commentSize;       /* 0x14 */
    unsigned int bytesBefore;       /* 0x18 */
    char pad_1C[0xC];
    unsigned int centralPos;        /* 0x28 */
    unsigned int centralSize;       /* 0x2C */
    unsigned int centralOffset;     /* 0x30 */
    char pad_34[0x44];
    void *cur;                      /* 0x78 */
    char pad_7C[0x324];
    char path[1];                   /* 0x3A0 */
} ApeZipDirectoryNode;

extern char D_FE_00130570[];
extern char D_FE_00130240[];

extern char *Strstr__9ApeStringPCcT1(const char *haystack, const char *needle);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);
extern unsigned int SearchCentralDir__19ApeZipDirectoryNodeb(ApeZipDirectoryNode *self, int encrypted);
extern char GetLong__19ApeZipDirectoryNodeRUi(ApeZipDirectoryNode *self, unsigned int *out);
extern char GetShort__19ApeZipDirectoryNodeRUi(ApeZipDirectoryNode *self, unsigned int *out);
extern char *NormalizeFilename__19ApeZipDirectoryNodePCc(ApeZipDirectoryNode *self, const char *name);
extern int GoToFirstFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);
extern int GenCache__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);

static __inline__ unsigned int Seek(ApeFile *file, long long offset, int origin)
{
    return file->vtable->seek((char *)file + file->vtable->seekDelta, offset, origin);
}

static __inline__ void Close(ApeFile *file)
{
    file->vtable->close((char *)file + file->vtable->closeDelta);
}

int Open__19ApeZipDirectoryNodePCcT1(ApeZipDirectoryNode *self, const char *name, const char *path)
{
    unsigned int signature;
    unsigned int disk;
    unsigned int centralDisk;
    unsigned int totalFiles;
    unsigned int centralPos;
    char *encrypted;
    int status = 1;

    encrypted = Strstr__9ApeStringPCcT1(name, D_FE_00130570);
    self->file = Open__7ApeFilePCcT1(name, D_FE_00130240);
    if (self->file == 0) {
        return 0;
    }

    centralPos = SearchCentralDir__19ApeZipDirectoryNodeb(self, encrypted != 0);
    if (centralPos == 0) {
        status = 0;
    }
    Seek(self->file, centralPos, 0);
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &signature) != 1) {
        status = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &disk) != 1) {
        status = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &centralDisk) != 1) {
        status = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->numFiles) != 1) {
        status = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &totalFiles) != 1) {
        status = 0;
    }
    if (totalFiles != self->numFiles || centralDisk != 0 || disk != 0) {
        status = -0x66;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &self->centralSize) != 1) {
        status = 0;
    }
    if (GetLong__19ApeZipDirectoryNodeRUi(self, &self->centralOffset) != 1) {
        status = 0;
    }
    if (GetShort__19ApeZipDirectoryNodeRUi(self, &self->commentSize) != 1) {
        status = 0;
    }
    if (centralPos < self->centralOffset + self->centralSize && status == 1) {
        status = -0x66;
    }
    if (status != 1) {
        Close(self->file);
        return 0;
    }

    self->bytesBefore = centralPos - (self->centralOffset + self->centralSize);
    self->centralPos = centralPos;
    self->cur = 0;
    if (path != 0) {
        Strcpy__9ApeStringPcPCc(self->path, NormalizeFilename__19ApeZipDirectoryNodePCc(self, path));
    } else {
        self->path[0] = 0;
    }
    GoToFirstFile__19ApeZipDirectoryNode(self);
    GenCache__19ApeZipDirectoryNode(self);
    return 1;
}
