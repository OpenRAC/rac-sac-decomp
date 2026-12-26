/* sceMcRename -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcRename.c (commit 3470a58cb).
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int port;
    int slot;
    int flags;
    int unk0C;
    void *unk10;
    char name[0x400];
} MemoryCardRenameParam;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern MemoryCardRenameParam D_FE_00252370;
extern char D_FE_00252320[];
extern int D_FE_00253880[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern char *strncpy(char *, const char *, unsigned int);
extern int FlushCache(int);
extern void func_FE_0D15C8(void);

int sceMcRename(int port, int slot, char *name1, char *name2) {
    MemoryCardRenameParam *request;
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    if (name1 == 0 || name1[0] == 0 || name2 == 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0xD2;
    }
    request = &D_FE_00252370;
    request->port = port;
    request->slot = slot;
    request->flags = 0x10;
    strncpy(request->name, name1, 0x3FF);
    request->name[0x3FF] = 0;
    strncpy(D_FE_00252320, name2, 0x20);
    request->unk10 = D_FE_00252320 - 0x20;
    FlushCache(0);
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0xE, 1, request, 0x414, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 0x13;
    return 0;
}
