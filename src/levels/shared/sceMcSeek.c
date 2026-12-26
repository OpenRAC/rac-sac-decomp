/* sceMcSeek -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcSeek.c (commit 3470a58cb).
 */

/* sceMcSeek: lombyte-upstream sdk/storage/memory_card/sce_mc_seek.c.
 * The RPC end callback is func_FE_0D15C8 and the failure path returns -0x5B. */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int file_descriptor;
    unsigned char reserved_04[0xC];
    int offset;
    int origin;
} MemoryCardSeekRequest;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern MemoryCardSeekRequest D_FE_00252340;
extern int D_FE_00253880[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void func_FE_0D15C8(void);

int sceMcSeek(int file_descriptor, int offset, int origin) {
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    D_FE_00252340.file_descriptor = file_descriptor;
    D_FE_00252340.offset = offset;
    D_FE_00252340.origin = origin;
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 4, 1, &D_FE_00252340, 0x30, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 4;
    return 0;
}
