/* GoToNextFile__19ApeZipDirectoryNode -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the directory to its next entry and reads that entry's file info.
 * Returns -100 when the directory has no entries or is already on the last
 * one; clears the open flag when the directory has no entries.
 */

typedef struct ApeZipDirectoryNode {
    char pad_00[0x10];
    int numFiles;                   /* 0x10 */
    char pad_14[0x8];
    int fileIndex;                  /* 0x1C */
    int entryOffset;                /* 0x20 */
    int numEntries;                 /* 0x24 */
    char pad_28[0x2C];
    int hdrA;                       /* 0x54 */
    int hdrB;                       /* 0x58 */
    int hdrC;                       /* 0x5C */
    char pad_60[0x1C];
    char isOpen;                    /* 0x7C */
} ApeZipDirectoryNode;

extern int GetCurrentFileInfo__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);

signed char GoToNextFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self)
{
    int result;
    int step;
    int span;

    if (self->numEntries == 0) {
        return -100;
    }
    if (self->fileIndex + 1 == self->numFiles) {
        return -100;
    }
    self->fileIndex = self->fileIndex + 1;
    span = self->hdrB + 0x2E;
    step = self->hdrA + span + self->hdrC;
    self->entryOffset = self->entryOffset + step;
    result = GetCurrentFileInfo__19ApeZipDirectoryNode(self);
    if (self->numEntries == 0) {
        self->isOpen = 0;
    }
    return (signed char)result;
}
