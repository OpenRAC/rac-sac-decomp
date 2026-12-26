/* CreateIconSysFile__14MemCardManagerPCcb -- 1564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the save folder on the memory card with everything the console wants to see in it: an empty
 * save file with its header, its data and the checksum of the header again at the end, the three icons, the
 * icon description with the title broken in two lines between words, and the file that tells a damaged save.
 * Returns 0 after reporting an error.
 * The retail code also clears only the first four bytes of the two work buffers, and writes the data of the
 * last file from the address of the buffer pointer instead of the buffer. It sets the buffer pointer to 0
 * just before the allocation that overwrites it, and stores zeros again in fields of the icon description
 * that were just cleared.
 */

typedef struct tm {
    int field[9];                   /* 0x00 */
} tm;

typedef struct SaveSlotInfo {
    tm time;                        /* 0x00 */
    int offset;                     /* 0x24: place of the slot's data in the file */
} SaveSlotInfo;

typedef struct MCSaveFileHeader {
    unsigned int unk_00;            /* 0x00 */
    SaveSlotInfo slots[4];          /* 0x04 */
    int checksum;                   /* 0xA4 */
    unsigned int unk_A8;            /* 0xA8 */
} MCSaveFileHeader;

typedef struct MemCardInfoReq {
    int port;                               /* 0x00 */
    unsigned char quick;                    /* 0x04 */
    unsigned char needFormatted;            /* 0x05 */
    unsigned char sync;                     /* 0x06 */
} MemCardInfoReq;

typedef struct MemCardOpenReq {
    int port;                               /* 0x00 */
    const char *name;                       /* 0x04 */
    int mode;                               /* 0x08 */
    int file;                               /* 0x0C: set once the file is open */
    unsigned char unk_10;                   /* 0x10 */
    unsigned char unk_11;                   /* 0x11 */
    unsigned char sync;                     /* 0x12 */
} MemCardOpenReq;

typedef struct MemCardWriteReq {
    int file;                               /* 0x00 */
    const void *buffer;                     /* 0x04 */
    int size;                               /* 0x08 */
    unsigned char sync;                     /* 0x0C */
} MemCardWriteReq;

typedef struct MemCardCloseReq {
    int file;                               /* 0x00 */
    unsigned char sync;                     /* 0x04 */
} MemCardCloseReq;

typedef struct MemCardChDirReq {
    int port;                               /* 0x00 */
    const char *path;                       /* 0x04 */
    unsigned char sync;                     /* 0x08 */
} MemCardChDirReq;

/* The icon description of the console, "icon.sys". */
typedef struct IconSys {
    unsigned char head[4];                  /* 0x000 */
    unsigned short reserved1;               /* 0x004 */
    unsigned short lineFeed;                /* 0x006: where the second line of the title starts */
    unsigned int reserved2;                 /* 0x008 */
    unsigned int transparency;              /* 0x00C */
    int background[4][4];                   /* 0x010 */
    float lightDirection[3][4];             /* 0x050 */
    float lightColour[3][4];                /* 0x080 */
    float ambient[4];                       /* 0x0B0 */
    unsigned short title[34];               /* 0x0C0 */
    char viewIcon[64];                      /* 0x104 */
    char copyIcon[64];                      /* 0x144 */
    char deleteIcon[64];                    /* 0x184 */
    unsigned char reserved3[512];           /* 0x1C4 */
} IconSys;

extern "C" {
typedef struct MemCardManager MemCardManager;
typedef struct ApeMemStack ApeMemStack;

typedef struct MemCardManagerRef {
    MemCardManager *instance;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern const char D_FE_0011AF68[];
extern const char D_FE_0011AF70[];
extern const char D_FE_0011AF78[];
extern const char D_FE_0011AF88[];
extern const char D_FE_0011AFA0[];
extern const char D_FE_0011AFB0[];
extern const char D_FE_0011AFC8[];
extern const char D_FE_0011AFD8[];
extern const char D_FE_0011AFF0[];
extern void *memset(void *dst, int value, unsigned int size);
extern int Snprintf__9ApeStringPciPCce(char *out, int size, const char *format, ...);
extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);
extern ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(ApeMemStack *self, unsigned int size);
extern void Free__11ApeMemStackPv(ApeMemStack *self, void *block);
extern MCSaveFileHeader *__16MCSaveFileHeader(MCSaveFileHeader *self);
extern int OnStartCardInfo__14MemCardManagerPv(void *req);
extern int OnStartChDir__14MemCardManagerPv(void *req);
extern int OnStartMkDir__14MemCardManagerPv(void *req);
extern int OnStartOpenFile__14MemCardManagerPv(void *req);
extern int OnStartWriteFile__14MemCardManagerPv(void *req);
extern int OnStartCloseFile__14MemCardManagerPv(void *req);
extern void SetJobError__14MemCardManagerPCc(MemCardManager *self, const char *msg);

extern char *CreateFileNameWithCurrentPath__14MemCardManagerPCcT1Pci(const char *folder, const char *name, char *dest,
    int size);

extern int CreateIconFile__14MemCardManagerPCcN21(MemCardManager *self, const char *folder, const char *name,
    const char *resource);

extern void AsciiString2Sjis__14MemCardManagerPCcPUs(const char *src, unsigned short *dst);
extern const char *GetIconSysFileName__14MemCardManager(void);
extern const char *GetCorruptionDetectionFileName__14MemCardManager(void);

int CreateIconSysFile__14MemCardManagerPCcb(MemCardManager *self, const char *folder, int makeFolder);
}

int CreateIconSysFile__14MemCardManagerPCcb(MemCardManager *self, const char *folder, int makeFolder)
{
    IconSys icon;
    MemCardInfoReq info;

    info.quick = 1;
    info.sync = 1;
    info.needFormatted = 1;
    info.port = 0;
    if (!OnStartCardInfo__14MemCardManagerPv(&info)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }

    MemCardChDirReq changeDir;

    changeDir.port = 0;
    changeDir.path = D_FE_0011AF68;
    changeDir.sync = 1;
    if (!OnStartChDir__14MemCardManagerPv(&changeDir)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }
    if (makeFolder) {
        char path[32];
        MemCardChDirReq makeDir;

        Snprintf__9ApeStringPciPCce(path, 31, D_FE_0011AF70, folder);
        makeDir.port = 0;
        makeDir.path = path;
        makeDir.sync = 1;
        if (!OnStartMkDir__14MemCardManagerPv(&makeDir)) {
            SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
            return 0;
        }
    }

    char name[64];

    CreateFileNameWithCurrentPath__14MemCardManagerPCcT1Pci(folder, folder, name, 64);

    MemCardOpenReq open;

    open.name = name;
    open.mode = 0x203;
    open.sync = 1;
    open.port = 0;
    if (!OnStartOpenFile__14MemCardManagerPv(&open)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }

    MCSaveFileHeader header;

    __16MCSaveFileHeader(&header);

    MemCardWriteReq writeHeader;

    writeHeader.file = open.file;
    writeHeader.buffer = &header;
    writeHeader.size = sizeof(header);
    writeHeader.sync = 1;
    if (!OnStartWriteFile__14MemCardManagerPv(&writeHeader)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }

    void *data = 0;
    int size = 0x6EB80;

    data = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), size);
    memset(data, 0, 4);

    MemCardWriteReq writeData;

    writeData.buffer = data;
    writeData.file = open.file;
    writeData.size = size;
    writeData.sync = 1;
    if (!OnStartWriteFile__14MemCardManagerPv(&writeData)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), data);
        return 0;
    }
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), data);

    MemCardWriteReq writeChecksum;

    writeChecksum.file = open.file;
    writeChecksum.buffer = &header.checksum;
    writeChecksum.size = 4;
    writeChecksum.sync = 1;
    if (!OnStartWriteFile__14MemCardManagerPv(&writeChecksum)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }

    MemCardCloseReq close;

    close.sync = 1;
    close.file = open.file;
    if (!OnStartCloseFile__14MemCardManagerPv(&close)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }
    CreateIconFile__14MemCardManagerPCcN21(self, folder, D_FE_0011AF78, D_FE_0011AF88);
    CreateIconFile__14MemCardManagerPCcN21(self, folder, D_FE_0011AFA0, D_FE_0011AFB0);
    CreateIconFile__14MemCardManagerPCcN21(self, folder, D_FE_0011AFC8, D_FE_0011AFD8);
    memset(&icon, 0, sizeof(icon));
    icon.head[0] = 'P';
    icon.head[1] = 'S';
    icon.head[2] = '2';
    icon.head[3] = 'D';
    icon.transparency = 0x79;
    icon.lightDirection[0][0] = 1.0f;
    icon.lightDirection[0][1] = 0.0f;
    icon.lightDirection[0][2] = 0.0f;
    icon.lightDirection[0][3] = 0.0f;
    icon.lightDirection[1][0] = 0.0f;
    icon.lightDirection[1][1] = 1.0f;
    icon.lightDirection[1][2] = 0.0f;
    icon.lightDirection[1][3] = 0.0f;
    icon.lightDirection[2][0] = 0.0f;
    icon.lightDirection[2][1] = 0.0f;
    icon.lightDirection[2][2] = 1.0f;
    icon.lightDirection[2][3] = 0.0f;
    icon.lightColour[0][0] = 0.0f;
    icon.lightColour[0][1] = 0.0f;
    icon.lightColour[0][2] = 0.0f;
    icon.lightColour[0][3] = 0.0f;
    icon.lightColour[1][0] = 0.0f;
    icon.lightColour[1][1] = 0.0f;
    icon.lightColour[1][2] = 0.0f;
    icon.lightColour[1][3] = 0.0f;
    icon.lightColour[2][0] = 0.0f;
    icon.lightColour[2][1] = 0.0f;
    icon.lightColour[2][2] = 0.0f;
    icon.lightColour[2][3] = 0.0f;
    icon.ambient[0] = 1.0f;
    icon.ambient[1] = 1.0f;
    icon.ambient[2] = 1.0f;
    icon.ambient[3] = 0.0f;

    char title[32];

    Strncpy__9ApeStringPcPCci(title, D_FE_0011AFF0, 31);
    title[31] = 0;
    icon.lineFeed = 32;

    const char *word = title;
    int perLine = 16;           /* characters of two bytes on a line of the title */
    const char *text = title;
    int left = 16;
    int line = 0;

    while (1) {
        int length;

        while (*text != ' ' && *text != 0) {
            text++;
        }
        length = text - word;
        if (left >= length) {
            left -= length;
            if (left != 0 && *text != 0) {
                left--;
            }
            if (left == 0) {
                icon.lineFeed = perLine * 2;
                line++;
                left = 16;
                if (line == 2) {
                    break;
                }
            }
        } else if (line == 0) {
            icon.lineFeed = (15 - left) * 2;
            line = 1;
            left = 16;
            left -= length;
            if (left != 0) {
                left--;
            }
            if (left == 0) {
                icon.lineFeed = 32;
                break;
            }
        }
        if (*text++ == 0) {
            break;
        }
        word = text;
    }
    AsciiString2Sjis__14MemCardManagerPCcPUs(title, icon.title);
    Strncpy__9ApeStringPcPCci(icon.viewIcon, D_FE_0011AF78, 64);
    Strncpy__9ApeStringPcPCci(icon.copyIcon, D_FE_0011AFA0, 64);
    Strncpy__9ApeStringPcPCci(icon.deleteIcon, D_FE_0011AFC8, 64);

    MemCardOpenReq openIcon;

    openIcon.sync = 1;
    openIcon.name = GetIconSysFileName__14MemCardManager();
    openIcon.mode = 0x203;
    openIcon.port = 0;
    if (!OnStartOpenFile__14MemCardManagerPv(&openIcon)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }

    int file = openIcon.file;
    MemCardWriteReq writeIcon;

    writeIcon.size = sizeof(icon);
    writeIcon.sync = 1;
    writeIcon.buffer = &icon;
    writeIcon.file = file;
    if (!OnStartWriteFile__14MemCardManagerPv(&writeIcon)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }

    MemCardCloseReq closeIcon;

    closeIcon.file = file;
    closeIcon.sync = 1;
    if (!OnStartCloseFile__14MemCardManagerPv(&closeIcon)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }

    MemCardOpenReq openCheck;

    openCheck.sync = 1;
    openCheck.name = GetCorruptionDetectionFileName__14MemCardManager();
    openCheck.mode = 0x202;
    openCheck.file = -1;
    openCheck.port = 0;
    if (!OnStartOpenFile__14MemCardManagerPv(&openCheck)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }

    unsigned int magic = 0xE43DD9CF;
    MemCardWriteReq writeCheckMagic;

    writeCheckMagic.buffer = &magic;
    writeCheckMagic.file = openCheck.file;
    writeCheckMagic.size = 4;
    writeCheckMagic.sync = 1;
    if (!OnStartWriteFile__14MemCardManagerPv(&writeCheckMagic)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }
    size = 0x29164;
    data = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), size);
    memset(data, 0, 4);

    MemCardWriteReq writeCheck;

    writeCheck.file = openCheck.file;
    writeCheck.buffer = &data;
    writeCheck.size = size;
    writeCheck.sync = 1;
    if (!OnStartWriteFile__14MemCardManagerPv(&writeCheck)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), data);
        return 0;
    }
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), data);

    MemCardCloseReq closeCheck;

    closeCheck.file = openCheck.file;
    closeCheck.sync = 1;

    int result;
    int closed = OnStartCloseFile__14MemCardManagerPv(&closeCheck);

    if (closed) {
        result = closed;
    } else {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        result = 0;
    }
    return result;
}
