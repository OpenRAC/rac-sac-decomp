/* sceMcGetDir -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcGetDir.c (commit 3470a58cb).
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int port;
    int slot;
    int maxent;
    int unk0C;
    int unk10;
    char name[0x400];
} MemoryCardDirParam;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern MemoryCardDirParam D_FE_00252370;
extern int D_FE_00253880[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifWriteBackDCache(void *, int);
extern char *strncpy(char *, const char *, unsigned int);
extern void func_FE_0D15C8(void);

int sceMcGetDir(int port, int slot, char *path, int maxent, int arg4, int arg5) {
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
    D_FE_00252370.port = port;
    D_FE_00252370.slot = slot;
    D_FE_00252370.maxent = maxent;
    D_FE_00252370.unk0C = arg4;
    D_FE_00252370.unk10 = arg5;
    strncpy(D_FE_00252370.name, path, 0x3FF);
    D_FE_00252370.name[0x3FF] = 0;
    if (arg4 >= 0) {
        sceSifWriteBackDCache((void *)arg5, arg4 << 6);
    }
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0xD, 1, &D_FE_00252370, 0x414, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 0xD;
    return 0;
}
