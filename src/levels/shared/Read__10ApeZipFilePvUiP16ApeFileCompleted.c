/* Read__10ApeZipFilePvUiP16ApeFileCompleted -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes this file the directory's current one, reads from it and advances
 * the position by the number of bytes read.
 */

typedef struct ApeZipDirectoryNode {
    char pad_00[0x78];
    void *cur;                      /* 0x78 */
} ApeZipDirectoryNode;

typedef struct ApeZipFile {
    char pad_000[0x100];
    unsigned int position;          /* 0x100 */
    char pad_104[0x14];
    ApeZipDirectoryNode *directory; /* 0x118 */
    void *file;                     /* 0x11C */
} ApeZipFile;

extern int ReadCurFile__19ApeZipDirectoryNodePvUi(ApeZipDirectoryNode *self, void *buffer,
                                                  unsigned int size);

int Read__10ApeZipFilePvUiP16ApeFileCompleted(ApeZipFile *self, void *buffer, unsigned int size,
                                              void *completed)
{
    int count;

    self->directory->cur = self->file;
    count = ReadCurFile__19ApeZipDirectoryNodePvUi(self->directory, buffer, size);
    self->position += count;
    return count;
}
