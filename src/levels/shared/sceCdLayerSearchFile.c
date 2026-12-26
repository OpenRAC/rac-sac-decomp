/* sceCdLayerSearchFile -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a file on one layer of the disc by its path: binds the search server on the I/O processor when that is
 * still to be done, sends it the path, and copies the found entry (place, size, name and date) to the caller.
 * Returns the answer of the server, or 0 when the library is busy or the call fails. The retail code also waits in
 * empty loops between two tries to bind the server.
 */

typedef struct CdFile {
    unsigned int lsn;               /* 0x00 */
    unsigned int size;              /* 0x04 */
    char name[16];                  /* 0x08 */
    unsigned char date[8];          /* 0x18 */
    unsigned int flag;              /* 0x20 */
} CdFile;

typedef struct SearchRequest {
    CdFile file;                    /* 0x000 */
    char path[256];                 /* 0x024 */
    void *reply;                    /* 0x124 */
    unsigned int layer;             /* 0x128 */
} SearchRequest;

typedef struct CdRpcClient {
    unsigned char pad[0x24];
    int server;                     /* 0x24 */
} CdRpcClient;

extern int SCE_CD_debug;
extern volatile int _sceCd_ncmd_semid;
extern int D_FE_0010AA5C;
extern int D_FE_0010AA8C;
extern CdRpcClient D_FE_00256400;
extern SearchRequest D_FE_00256280;
extern int D_FE_002563C0[];
extern const char D_FE_0013EF38[];
extern const char D_FE_0013EF58[];
extern const char D_FE_0013EF70[];
extern const char D_FE_0013EF80[];
extern const char D_FE_0013EF90[];
extern void func_FE_0D35B8(void);
extern int PollSema(int id);
extern int SignalSema(int id);
extern int sceCdSync(int mode);
extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(CdRpcClient *client, unsigned int id, int mode);
extern int sceSifCallRpc(CdRpcClient *client, int command, int mode, void *send, int sendSize, void *receive, int receiveSize, void *callback, void *argument);
extern void sceSifWriteBackDCache(void *data, int size);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void scePrintf(const char *format, ...);

unsigned int sceCdLayerSearchFile(CdFile *file, const char *path, unsigned int layer)
{
    int i;
    int delay;
    unsigned int result;

    func_FE_0D35B8();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid))
        return 0;
    D_FE_0010AA5C = 1;
    if (sceCdSync(1) != 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_FE_0010AA8C < 0) {
        while (1) {
            if (sceSifBindRpc(&D_FE_00256400, 0x80000597, 0) < 0) {
                if (SCE_CD_debug > 0)
                    scePrintf(D_FE_0013EF38);
                delay = 0x100000;
                while (delay--) {
                }
                continue;
            }
            if (D_FE_00256400.server != 0) {
                D_FE_0010AA8C = 0;
                break;
            }
            delay = 0x100000;
            while (delay--) {
            }
        }
    }
    for (i = 0; i < 256; i++) {
        if ((D_FE_00256280.path[i] = path[i]) == 0)
            break;
    }
    if (i == 256)
        D_FE_00256280.path[255] = 0;
    if (SCE_CD_debug > 0)
        scePrintf(D_FE_0013EF58, D_FE_00256280.path);
    D_FE_00256280.layer = layer;
    D_FE_00256280.reply = &D_FE_00256280;
    sceSifWriteBackDCache(&D_FE_00256280, sizeof(D_FE_00256280));
    if (sceSifCallRpc(&D_FE_00256400, 0, 0, &D_FE_00256280, sizeof(D_FE_00256280), D_FE_002563C0, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    memcpy(file, (void *)((unsigned int)&D_FE_00256280 | 0x20000000), sizeof(*file));
    if (SCE_CD_debug > 0)
        scePrintf(D_FE_0013EF70, file->name);
    if (SCE_CD_debug > 0)
        scePrintf(D_FE_0013EF80, file->size);
    if (SCE_CD_debug > 0)
        scePrintf(D_FE_0013EF90, file->lsn);
    result = *(unsigned int *)((unsigned int)D_FE_002563C0 | 0x20000000);
    SignalSema(_sceCd_ncmd_semid);
    return result;
}
