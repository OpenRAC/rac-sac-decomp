/* sceMcChangeThreadPriority -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the memory-card RPC that changes a thread priority, guarded by the
 * client's initialisation flag and the request semaphore.
 *
 * Adapted from rac5-sm-decomp src/boot/sceMcClose.c.
 */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;     /* +0x24 */
} MemoryCardRpcClient;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern int D_FE_00252340[];
extern int D_FE_00253880[];
extern char func_FE_0D15C8[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int sceMcChangeThreadPriority(int priority) {
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    D_FE_00252340[5] = priority;
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0x14, 1, D_FE_00252340, 0x30, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 0x14;
    return 0;
}
