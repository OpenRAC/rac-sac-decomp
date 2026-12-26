/* sceMcWriteFast -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Memory card write over RPC: checks the client, takes the semaphore, fills
 * the shared request record, writes back the data cache and issues the RPC;
 * on success it marks the card status as a write.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/sceMcRead.c.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;     /* 0x24 */
} MemoryCardRpcClient;

typedef struct {
    int fd;                 /* 0x00 */
    int unk04;
    int unk08;
    int byte_count;         /* 0x0C */
    int unk10;
    int unk14;
    void *dest;             /* 0x18 */
    void *transfer;         /* 0x1C */
} McWriteParam;

extern MemoryCardRpcClient D_FE_002522C0;
extern McWriteParam D_FE_00252340;
extern char D_FE_002527C0[];
extern char D_FE_00253880[];
extern int D_FE_0010A904;
extern int D_FE_0010A900;
extern char func_FE_0D15C8[];

extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifWriteBackDCache(void *, int);

int sceMcWriteFast(int fd, void *buf, int count)
{
    McWriteParam *request;
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904) < 0) {
        return -0xC8;
    }
    request = &D_FE_00252340;
    request->fd = fd;
    request->transfer = D_FE_002527C0;
    request->dest = buf;
    request->byte_count = count;
    sceSifWriteBackDCache(buf, count);
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0x1B, 1, request, 0x30, D_FE_00253880, 4,
                               func_FE_0D15C8, 0);
    if (rpc_result == 0) {
        D_FE_0010A900 = 0x1B;
    } else {
        SignalSema(D_FE_0010A904);
    }
    return rpc_result;
}
