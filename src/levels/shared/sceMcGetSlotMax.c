/* sceMcGetSlotMax -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcGetSlotMax.c (commit 3470a58cb).
 */

/* sceMcGetSlotMax: the port is
 * written at request+4; the RPC is asynchronous (mode 0) and the slot count is
 * read from the receive buffer. */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int reserved_00;
    int port;
} MemoryCardSlotRequest;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern MemoryCardSlotRequest D_FE_00252340;
extern int D_FE_00253880[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int sceMcGetSlotMax(int port) {
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    D_FE_00252340.port = port;
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0x15, 0, &D_FE_00252340, 0x30, D_FE_00253880, 4, 0, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    SignalSema(D_FE_0010A904[0]);
    return D_FE_00253880[0];
}
