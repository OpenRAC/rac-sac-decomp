/* sceMcUnformat -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the memory card server to unformat the card in the given port and slot.
 *
 * Adapted from rac5-sm-decomp src/boot/sceMcFormat.c.
 */

/* Same RPC shape as sceMcFormat (lombyte sce_mc_format.c); the request
 * carries the port at +4 and the slot at +8. */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int reserved_00;
    int port;
    int slot;
} MemoryCardFormatRequest;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern MemoryCardFormatRequest D_FE_00252340;
extern int D_FE_00253880[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void func_FE_0D15C8(void);

int sceMcUnformat(int port, int slot) {
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    D_FE_00252340.port = port;
    D_FE_00252340.slot = slot;
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0x11, 1, &D_FE_00252340, 0x30, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 0x11;
    return 0;
}
