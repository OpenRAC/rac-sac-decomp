/* GenCache__19ApeZipDirectoryNode -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the name cache of the zip directory: empties the hash buckets,
 * walks all files and links one entry with the full name and the directory
 * offset for each named file. Returns the number of entries cut to a signed
 * byte, 0 without files.
 * The status of the step to the first file is dropped, as is the length
 * that the formatter returns.
 */

typedef struct ZipEntry {
    int offset;                     /* 0x0 */
    char name[0x100];               /* 0x4 */
    struct ZipEntry *next;          /* 0x104 */
} ZipEntry;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x20];
    int entryOffset;                /* 0x20 */
    int currentFileOk;              /* 0x24 */
    char pad_28[0x54];
    char curName[0x120];            /* 0x7C */
    int cacheCount;                 /* 0x19C */
    ZipEntry *buckets[128];         /* 0x1A0 */
    char path[1];                   /* 0x3A0 */
} ApeZipDirectoryNode;

extern int GoToFirstFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);
extern signed char GoToNextFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);
extern int HashString__19ApeZipDirectoryNodePCc(ApeZipDirectoryNode *self, const char *name);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int Sprintf__9ApeStringPcPCce(char *dst, const char *format, ...);

char GenCache__19ApeZipDirectoryNode(ApeZipDirectoryNode *self)
{
    int i;
    int count;

    if (self->currentFileOk == 0) {
        return 0;
    }
    for (i = 0; i < 128; i++) {
        self->buckets[i] = 0;
    }
    count = 0;
    GoToFirstFile__19ApeZipDirectoryNode(self);
    do {
        if (self->curName[0] != 0) {
            ZipEntry *entry = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ZipEntry), 0, 0x10);
            int hash;

            count++;
            Sprintf__9ApeStringPcPCce(entry->name, "%s%s", self->path, self->curName);
            hash = HashString__19ApeZipDirectoryNodePCc(self, entry->name);
            entry->offset = self->entryOffset;
            entry->next = self->buckets[hash];
            self->buckets[hash] = entry;
        }
    } while (GoToNextFile__19ApeZipDirectoryNode(self) == 1);
    self->cacheCount = count;
    return count;
}
