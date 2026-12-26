/* sceMcClose -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcClose.c (commit 3470a58cb).
 */

/* sceMcClose: lombyte-upstream sdk/storage/memory_card/sce_mc_close.c.
 * Two RAC1 details do not hold here: the RPC end callback is func_FE_0D15C8
 * (not null) and the failure path returns -0x5B (not the RPC code). */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern int D_FE_00252340[];
extern int D_FE_00253880[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void func_FE_0D15C8(void);

int sceMcClose(int file_descriptor) {
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    D_FE_00252340[0] = file_descriptor;
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 3, 1, D_FE_00252340, 0x30, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 3;
    return 0;
}
