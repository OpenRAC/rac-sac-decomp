/* MountDirectory__10ApeZipFilePCcT1Ui -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens a zip archive as a directory and adds it to the list of mounted
 * ones. Returns its one-based handle, or 0 when it cannot be opened.
 */

typedef struct ApeZipDirectoryNode {
    char pad_000[0x4];
    void *stream;                   /* 0x004 */
    int field_08;                   /* 0x008 */
    int bufferSize;                 /* 0x00C */
    char pad_010[0x490];
} ApeZipDirectoryNode;

typedef struct DirectoryList {
    ApeZipDirectoryNode **items;    /* 0x0 */
    unsigned short count;           /* 0x4 */
    unsigned short capacity;        /* 0x6 */
} DirectoryList;

extern DirectoryList _10ApeZipFile$s_directoryList;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);
extern int Open__19ApeZipDirectoryNodePCcT1(ApeZipDirectoryNode *self, const char *name,
                                            const char *path);
extern int Append__t9ApeTArray1ZP19ApeZipDirectoryNodeRCP19ApeZipDirectoryNode(
    DirectoryList *self, ApeZipDirectoryNode *const *value);

static __inline__ ApeZipDirectoryNode *ConstructDirectory(ApeZipDirectoryNode *self)
{
    self->stream = 0;
    self->field_08 = 0;
    self->bufferSize = 0x4000;
    return self;
}

unsigned short MountDirectory__10ApeZipFilePCcT1Ui(const char *name, const char *path,
                                                   unsigned int flags)
{
    ApeZipDirectoryNode *directory;
    unsigned short handle;

    directory = ConstructDirectory(
        _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeZipDirectoryNode), 0, 16));
    if (Open__19ApeZipDirectoryNodePCcT1(directory, name, path) == 1) {
        Append__t9ApeTArray1ZP19ApeZipDirectoryNodeRCP19ApeZipDirectoryNode(
            &_10ApeZipFile$s_directoryList, &directory);
        handle = _10ApeZipFile$s_directoryList.count;
    } else {
        _Free__6ApeMemPv10ApeMemPool(directory, 0);
        handle = 0;
    }
    return handle;
}
