/* QueryDevice__10ApeZipFilePCcT1 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether one of the mounted zip directories holds the named file.
 * Names that climb to a parent directory are never found.
 */

typedef struct ApeZipDirectoryNode ApeZipDirectoryNode;

typedef struct DirectoryList {
    ApeZipDirectoryNode **items;    /* 0x0 */
    unsigned short count;           /* 0x4 */
    unsigned short capacity;        /* 0x6 */
} DirectoryList;

extern DirectoryList _10ApeZipFile$s_directoryList;
extern const char D_FE_00130320[];

extern char *Strstr__9ApeStringPCcT1(const char *haystack, const char *needle);
extern int FileExists__19ApeZipDirectoryNodePCci(ApeZipDirectoryNode *self, const char *name,
                                                 int caseSensitive);

static __inline__ ApeZipDirectoryNode **At(DirectoryList *self, int index)
{
    return &self->items[index];
}

int QueryDevice__10ApeZipFilePCcT1(const char *name, const char *mode)
{
    unsigned int count = _10ApeZipFile$s_directoryList.count;
    unsigned char i;

    if (count == 0) {
        return 0;
    }
    if (Strstr__9ApeStringPCcT1(name, D_FE_00130320) != 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (FileExists__19ApeZipDirectoryNodePCci(*At(&_10ApeZipFile$s_directoryList, i), name, 0)) {
            return 1;
        }
    }
    return 0;
}
