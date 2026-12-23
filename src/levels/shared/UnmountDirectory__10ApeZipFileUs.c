/* UnmountDirectory__10ApeZipFileUs -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the mounted zip directory with the given one-based handle, removes
 * it from the list and frees it. Returns whether there was one.
 */

typedef struct ApeZipDirectoryNode ApeZipDirectoryNode;

typedef struct DirectoryList {
    ApeZipDirectoryNode **items;    /* 0x0 */
    unsigned short count;           /* 0x4 */
    unsigned short capacity;        /* 0x6 */
} DirectoryList;

extern DirectoryList _10ApeZipFile$s_directoryList;

extern void Close__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);
extern void Delete__t9ApeTArray1ZP19ApeZipDirectoryNodei(DirectoryList *self, int index);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);

static __inline__ ApeZipDirectoryNode **At(DirectoryList *self, int index)
{
    return &self->items[index];
}

int UnmountDirectory__10ApeZipFileUs(unsigned short handle)
{
    int index = handle - 1;
    ApeZipDirectoryNode *directory = *At(&_10ApeZipFile$s_directoryList, index);
    int removed;

    if (directory != 0) {
        Close__19ApeZipDirectoryNode(directory);
        Delete__t9ApeTArray1ZP19ApeZipDirectoryNodei(&_10ApeZipFile$s_directoryList, index);
        _Free__6ApeMemPv10ApeMemPool(directory, 0);
        removed = 1;
    } else {
        removed = 0;
    }
    return removed;
}
