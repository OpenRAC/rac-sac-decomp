/* sceMcFlush -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends a flush request for a memory-card file descriptor over the memory
 * card RPC client, guarded by a semaphore; returns 0 on success, or a
 * negative error code.
 *
 * Adapted from rac-sac-decomp src/levels/shared/sceMcClose.c (the same RPC shape with
 * command 10 instead of 3, and the status set to 10 on success).
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904;
extern int D_FE_0010A900;
extern int D_FE_00252340[];
extern int D_FE_00253880[];
extern void func_FE_0D15C8(void);

extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int sceMcFlush(int file_descriptor)
{
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904) < 0) {
        return -0xC8;
    }
    D_FE_00252340[0] = file_descriptor;
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 10, 1, D_FE_00252340, 0x30,
                               D_FE_00253880, 4, (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904);
        return -0x5B;
    }
    D_FE_0010A900 = 10;
    return 0;
}
