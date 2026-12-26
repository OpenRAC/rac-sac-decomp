/* sceMcReadFast -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fast read of a file on the memory card. Returns -100 when the
 * library is not set up and -200 when another request is running. Otherwise it
 * keeps the read target for the request thread, fills the request record with the
 * receive buffer, writes that buffer back from the cache and calls function 22 of
 * the card service without waiting. A started call is stored as the pending
 * request, a failed one releases the semaphore; the result of the call is
 * returned.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/sceMcRead.c.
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
    void *data;
    void *transfer;
} McFastParam;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern McFastParam D_FE_00252340;
extern char D_FE_002527C0[];
extern int D_FE_00253880[];
extern unsigned char D_FE_002539C0[0x1000];    /* data received from the card service */
extern unsigned char *D_FE_002559C0;           /* the read target */
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifWriteBackDCache(void *, int);
extern void func_FE_0D15C8(void);

int sceMcReadFast(int fd, unsigned char *buf, int count)
{
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    D_FE_00252340.fd = fd;
    D_FE_00252340.byte_count = count;
    D_FE_00252340.data = D_FE_002539C0;
    D_FE_00252340.transfer = D_FE_002527C0;
    D_FE_002559C0 = buf;
    sceSifWriteBackDCache(D_FE_002539C0, 0x1000);
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0x16, 1, &D_FE_00252340, 0x30, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result == 0)
        D_FE_0010A900 = 0x16;
    else
        SignalSema(D_FE_0010A904[0]);
    return rpc_result;
}
