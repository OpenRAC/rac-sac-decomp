/* sceMcRead -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcRead.c (commit 3470a58cb).
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int fd;
    int unk04;
    int unk08;
    int byte_count;
    int unk10;
    int unk14;
    void *dest;
    void *transfer;
} McReadParam;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern McReadParam D_FE_00252340;
extern char D_FE_002527C0[];
extern int D_FE_00253880[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifWriteBackDCache(void *, int);
extern void func_FE_0D1A58(void);

int sceMcRead(int fd, void *buf, int count) {
    McReadParam *request;
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    request = &D_FE_00252340;
    request->fd = fd;
    request->dest = buf;
    request->byte_count = count;
    request->transfer = D_FE_002527C0;
    sceSifWriteBackDCache(buf, count);
    sceSifWriteBackDCache(D_FE_002527C0, 0xC0);
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 5, 1, request, 0x30, D_FE_00253880, 4,
                               (void *)func_FE_0D1A58, D_FE_002527C0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 5;
    return 0;
}
