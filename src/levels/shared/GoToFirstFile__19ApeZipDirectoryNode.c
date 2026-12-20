/* GoToFirstFile__19ApeZipDirectoryNode -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rewinds the directory to its first entry and reads that entry's file info;
 * clears the open flag when the directory has no entries.
 */

typedef struct ApeZipDirectoryNode {
    char pad_00[0x1C];
    int fileIndex;                  /* 0x1C */
    int entryOffset;                /* 0x20 */
    int numEntries;                 /* 0x24 */
    char pad_28[8];
    int firstEntryOffset;           /* 0x30 */
    char pad_34[0x48];
    char isOpen;                    /* 0x7C */
} ApeZipDirectoryNode;

extern int GetCurrentFileInfo__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);

int GoToFirstFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self)
{
    int result;

    self->fileIndex = 0;
    self->entryOffset = self->firstEntryOffset;
    result = GetCurrentFileInfo__19ApeZipDirectoryNode(self);
    if (self->numEntries == 0) {
        self->isOpen = 0;
    }
    return result;
}
