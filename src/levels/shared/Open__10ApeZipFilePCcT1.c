/* Open__10ApeZipFilePCcT1 -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for the named file in the mounted zip directories and returns a new
 * file object for it, or null when it is not found or cannot be opened. As in the
 * retail code, the constructor clears file and directory just before they are set.
 */

typedef struct ApeZipDirectoryNode {
    char pad_00[0x78];
    void *cur;                      /* 0x78 */
} ApeZipDirectoryNode;

typedef struct DirectoryList {
    ApeZipDirectoryNode **items;    /* 0x0 */
    unsigned short count;           /* 0x4 */
    unsigned short capacity;        /* 0x6 */
} DirectoryList;

typedef struct ApeZipFile {
    char pad_000[0x110];
    const void *vtbl;               /* 0x110 */
    char pad_114[0x4];
    ApeZipDirectoryNode *directory; /* 0x118 */
    void *file;                     /* 0x11C */
} ApeZipFile;

extern DirectoryList _10ApeZipFile$s_directoryList;
extern const unsigned char _vt$10ApeZipFile[];
extern const char D_FE_00130328[];

extern const char *MakeDeviceName__10ApeZipFilePCc(const char *name);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern int LocateFile__19ApeZipDirectoryNodePCci(ApeZipDirectoryNode *self, const char *name,
                                                 int caseSensitive);
extern int OpenCurFile__19ApeZipDirectoryNode(ApeZipDirectoryNode *self);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *__7ApeFilePCc(void *self, const char *name);

static __inline__ ApeZipFile *ConstructFile(ApeZipFile *self, const char *name)
{
    __7ApeFilePCc(self, name);
    self->vtbl = _vt$10ApeZipFile;
    self->file = 0;
    self->directory = 0;
    return self;
}

static __inline__ ApeZipDirectoryNode **At(DirectoryList *self, int index)
{
    return &self->items[index];
}

ApeZipFile *Open__10ApeZipFilePCcT1(const char *name, const char *mode)
{
    const char *deviceName;
    ApeZipFile *file;
    unsigned int count;
    unsigned char i;

    deviceName = MakeDeviceName__10ApeZipFilePCc(name);
    Make__9ApeStringPCce(D_FE_00130328, deviceName);
    count = _10ApeZipFile$s_directoryList.count;
    for (i = 0; i < count; i++) {
        if (LocateFile__19ApeZipDirectoryNodePCci(*At(&_10ApeZipFile$s_directoryList, i),
                                                  deviceName, 0) == 1) {
            if (OpenCurFile__19ApeZipDirectoryNode(*At(&_10ApeZipFile$s_directoryList, i)) != 1) {
                return 0;
            }
            file = ConstructFile(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeZipFile), 0, 16),
                                 deviceName);
            file->file = (*At(&_10ApeZipFile$s_directoryList, i))->cur;
            file->directory = *At(&_10ApeZipFile$s_directoryList, i);
            return file;
        }
    }
    return 0;
}
