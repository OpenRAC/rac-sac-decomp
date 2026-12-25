/* LocateFile__19ApeZipDirectoryNodePCci -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the named file the current one. The present file is kept when its
 * name matches; otherwise the hash bucket of the name is searched. Returns
 * 1 when found, 0 for a name that is too long and -100 when the file is not
 * there, with the old position restored.
 * The status of the file info call is dropped.
 */

typedef struct ZipEntry {
    int offset;                     /* 0x0 */
    char name[0x100];               /* 0x4 */
    struct ZipEntry *next;          /* 0x104 */
} ZipEntry;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x1C];
    int fileIndex;                  /* 0x1C */
    int entryOffset;                /* 0x20 */
    int currentFileOk;              /* 0x24 */
    char pad_28[0x54];
    char curName[0x120];            /* 0x7C */
    int cacheCount;                 /* 0x19C */
    ZipEntry *buckets[128];         /* 0x1A0 */
} ApeZipDirectoryNode;

extern int Strlen__9ApeStringPCc(const char *s);
extern int StringFileNameCompare__19ApeZipDirectoryNodePCcT1i(ApeZipDirectoryNode *self,
                                                             const char *a, const char *b,
                                                             int caseSensitive);
extern char *NormalizeFilename__19ApeZipDirectoryNodePCc(ApeZipDirectoryNode *self, const char *name);
extern int HashString__19ApeZipDirectoryNodePCc(ApeZipDirectoryNode *self, const char *name);
extern signed char GetCurrentFileInfo__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);

int LocateFile__19ApeZipDirectoryNodePCci(ApeZipDirectoryNode *self, const char *name,
                                          int caseSensitive)
{
    char *normalized;
    ZipEntry *entry;
    int savedOffset;
    int savedIndex;

    if (Strlen__9ApeStringPCc(name) >= 0x100) {
        return 0;
    }
    if (self->currentFileOk == 0) {
        return -100;
    }
    if (self->curName[0] != 0
        && StringFileNameCompare__19ApeZipDirectoryNodePCcT1i(self, self->curName, name,
                                                             caseSensitive) == 0) {
        return 1;
    }
    normalized = NormalizeFilename__19ApeZipDirectoryNodePCc(self, name);
    savedIndex = self->fileIndex;
    savedOffset = self->entryOffset;
    entry = self->buckets[HashString__19ApeZipDirectoryNodePCc(self, normalized)];
    while (entry != 0) {
        if (StringFileNameCompare__19ApeZipDirectoryNodePCcT1i(self, normalized, entry->name,
                                                              caseSensitive) == 0) {
            self->entryOffset = entry->offset;
            GetCurrentFileInfo__19ApeZipDirectoryNode(self);
            if (self->currentFileOk != 0) {
                return 1;
            }
            self->curName[0] = 0;
            break;
        }
        entry = entry->next;
    }
    self->fileIndex = savedIndex;
    self->entryOffset = savedOffset;
    return -100;
}
