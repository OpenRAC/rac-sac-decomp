/* sceMcChdir -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Memory-card change-directory RPC wrapper: checks the client is up and the
 * semaphore is free, copies the path into the request buffer, writes the
 * request back to memory, calls the card RPC and records the result status.
 *
 * Adapted from rac5-sm-decomp src/boot/sceMcOpen.c (same RPC and semaphore
 * shape); the request layout and the change-directory call are from the listing.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int port;
    int slot;
    int pad_08[2];
    char *dir_10;
    char name[0x400];
} MemoryCardDirParam;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern MemoryCardDirParam D_FE_00252370;
extern char D_FE_00252880[];
extern int D_FE_00253880[];
extern char func_FE_0D21F8[];

extern int PollSema(int);
extern int SignalSema(int);
extern void sceSifWriteBackDCache(void *p, int size);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern char *strncpy(char *, const char *, unsigned int);

int sceMcChdir(int port, int slot, char *path, int cbarg)
{
    MemoryCardDirParam *request;
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    if (path == 0 || path[0] == 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0xD2;
    }
    request = &D_FE_00252370;
    request->port = port;
    request->slot = slot;
    request->dir_10 = D_FE_00252880;
    strncpy(request->name, path, 0x3FF);
    request->name[0x3FF] = 0;
    sceSifWriteBackDCache(D_FE_00252880, 0x400);
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0xC, 1, request, 0x414, D_FE_00253880, 4,
                               func_FE_0D21F8, (void *)cbarg);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 0xC;
    return 0;
}
