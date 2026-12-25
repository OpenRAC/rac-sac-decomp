/* GetStringForDir__19ApeZipDirectoryNodePCcT1PP16ApeZipSearchFilei -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the cached file names that start with a directory name and end
 * with a given extension. Each match gets a new search record with a copy
 * of the name without the directory; returns the number of records, at most
 * the given limit.
 * The pointer that the string copy returns is dropped.
 */

typedef struct ZipEntry {
    int offset;                     /* 0x0 */
    char name[0x100];               /* 0x4 */
    struct ZipEntry *next;          /* 0x104 */
} ZipEntry;

typedef struct ApeZipSearchFile {
    char *name;                     /* 0x0 */
    int unk_04;                     /* 0x4 */
} ApeZipSearchFile;

typedef struct ApeZipDirectoryNode {
    char pad_00[0x1A0];
    ZipEntry *buckets[128];         /* 0x1A0 */
} ApeZipDirectoryNode;

extern int Strlen__9ApeStringPCc(const char *s);
extern int Strnicmp__9ApeStringPCcT1i(const char *a, const char *b, int count);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

int GetStringForDir__19ApeZipDirectoryNodePCcT1PP16ApeZipSearchFilei(ApeZipDirectoryNode *self,
                                                                     const char *dir,
                                                                     const char *extension,
                                                                     ApeZipSearchFile **files,
                                                                     int maxFiles)
{
    int count = 0;
    int dirLength;
    int extensionLength;
    int i;

    if (maxFiles == 0) {
        return 0;
    }
    dirLength = Strlen__9ApeStringPCc(dir);
    extensionLength = Strlen__9ApeStringPCc(extension);
    for (i = 0; i < 128; i++) {
        ZipEntry *entry;

        for (entry = self->buckets[i]; entry != 0; entry = entry->next) {
            char *name = entry->name;
            int length = Strlen__9ApeStringPCc(name);

            if (dirLength != 0
                && (dirLength + extensionLength >= length
                    || Strnicmp__9ApeStringPCcT1i(name, dir, dirLength) != 0)) {
                continue;
            }
            if (extensionLength < length
                && Strnicmp__9ApeStringPCcT1i(extension, name + length - extensionLength,
                                              extensionLength) == 0) {
                if (dirLength != 0) {
                    name += dirLength + 1;
                }
                files[count] = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeZipSearchFile), 0, 0x10);
                files[count]->name =
                    _Alloc__6ApeMemUi10ApeMemPooli(Strlen__9ApeStringPCc(name) + 1, 0, 0x10);
                Strcpy__9ApeStringPcPCc(files[count]->name, name);
                count++;
                if (count == maxFiles) {
                    return count;
                }
            }
        }
    }
    return count;
}
