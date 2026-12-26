/* CreateIconFile__14MemCardManagerPCcN21 -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies an icon from the resources of the game to a file in the save folder of the memory
 * card. On an error reports that the job has failed and returns 0. The retail code also
 * leaves the returned value unset when the copy succeeds.
 */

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

typedef struct MemCardManager MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *instance;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;

extern char *CreateFileNameWithCurrentPath__14MemCardManagerPCcT1Pci(const char *folder, const char *name, char *dest,
    int size);

extern void *ReadFile__7ApeFilePCcPUi(const char *name, unsigned int *size);
extern void FreeFile__7ApeFilePv(void *data);
extern int OnStartOpenFile__14MemCardManagerPv(void *req);
extern int OnStartWriteFile__14MemCardManagerPv(void *req);
extern int OnStartCloseFile__14MemCardManagerPv(void *req);
extern void SetJobError__14MemCardManagerPCc(MemCardManager *self, const char *message);

int CreateIconFile__14MemCardManagerPCcN21(MemCardManager *self, const char *folder, const char *name, const char *resource)
{
    char path[64];
    MemCardOpenReq open;
    MemCardWriteReq write;
    MemCardCloseReq close;
    unsigned int size;
    void *data;
    int file;

    CreateFileNameWithCurrentPath__14MemCardManagerPCcT1Pci(folder, name, path, 64);
    data = ReadFile__7ApeFilePCcPUi(resource, &size);
    if (data == 0) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }
    open.sync = 1;
    open.name = path;
    open.mode = 0x202;
    open.port = 0;
    if (!OnStartOpenFile__14MemCardManagerPv(&open)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }
    file = open.file;
    write.size = size;
    write.sync = 1;
    write.file = file;
    write.buffer = data;
    if (!OnStartWriteFile__14MemCardManagerPv(&write)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }
    close.sync = 1;
    close.file = file;
    if (!OnStartCloseFile__14MemCardManagerPv(&close)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
        return 0;
    }
    FreeFile__7ApeFilePv(data);
}
