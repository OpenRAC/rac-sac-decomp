/* FileExists__19ApeZipDirectoryNodePCci -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Normalizes the file name, hashes it and walks that hash bucket's entries
 * looking for a matching name.
 */

typedef struct ZipEntry {
    char pad_00[0x4];
    char name[0x100];           /* 0x4 */
    struct ZipEntry *next;      /* 0x104 */
} ZipEntry;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x1A0];
    ZipEntry *buckets[1];       /* 0x1A0 */
} ApeZipDirectoryNode;

extern char *NormalizeFilename__19ApeZipDirectoryNodePCc(ApeZipDirectoryNode *self, const char *name);
extern int HashString__19ApeZipDirectoryNodePCc(ApeZipDirectoryNode *self, const char *name);
extern int StringFileNameCompare__19ApeZipDirectoryNodePCcT1i(ApeZipDirectoryNode *self,
                                                             const char *a, const char *b,
                                                             int caseSensitive);

int FileExists__19ApeZipDirectoryNodePCci(ApeZipDirectoryNode *self, const char *name,
                                          int caseSensitive)
{
    char *normalized;
    ZipEntry *entry;

    normalized = NormalizeFilename__19ApeZipDirectoryNodePCc(self, name);
    entry = self->buckets[HashString__19ApeZipDirectoryNodePCc(self, normalized)];
    while (entry != 0) {
        if (StringFileNameCompare__19ApeZipDirectoryNodePCcT1i(self, normalized, entry->name,
                                                              caseSensitive) == 0) {
            return 1;
        }
        entry = entry->next;
    }
    return 0;
}
