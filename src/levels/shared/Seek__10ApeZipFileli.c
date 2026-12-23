/* Seek__10ApeZipFileli -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes this file the directory's current one and moves its read position:
 * from the start (0), from the current position (1) or from the end (2).
 */

typedef struct ApeZipDirectoryNode {
    char pad_00[0x78];
    void *cur;                      /* 0x78 */
} ApeZipDirectoryNode;

typedef struct ApeZipFileVtbl {
    char pad_00[0x30];
    short getSizeDelta;             /* 0x30 */
    int (*getSize)(void *self);     /* 0x34 */
} ApeZipFileVtbl;

typedef struct ApeZipFile {
    char pad_000[0x100];
    int position;                   /* 0x100 */
    char pad_104[0xC];
    const ApeZipFileVtbl *vtbl;     /* 0x110 */
    char pad_114[0x4];
    ApeZipDirectoryNode *directory; /* 0x118 */
    void *file;                     /* 0x11C */
} ApeZipFile;

extern void SeekCurFile__19ApeZipDirectoryNodeUiUc(ApeZipDirectoryNode *self, unsigned int offset,
                                                  unsigned char whence);

int Seek__10ApeZipFileli(ApeZipFile *self, long long offset, int whence)
{
    self->directory->cur = self->file;
    SeekCurFile__19ApeZipDirectoryNodeUiUc(self->directory, offset, whence);
    switch (whence) {
    case 0:
        self->position = offset;
        break;
    case 1:
        self->position += offset;
        break;
    case 2:
        self->position = self->vtbl->getSize((char *)self + self->vtbl->getSizeDelta) - offset;
        break;
    }
    return 0;
}
