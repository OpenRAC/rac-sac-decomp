/* sceMcReadFast -- 272 bytes. FE.REL 0x0D3078 (31 placements).
 *
 * Not a match. Profile sdk991111:-O2 -G0.
 * First difference: body byte 0x62; 10 of 68 words differ.
 * Control flow matches, and so do the stored values, but the compiled code
 * materialises the high halves of the global addresses in a different order
 * than retail. Retail forms the destination-buffer address first and the
 * global pointer address last, whereas the attempt forms the global pointer
 * address first, which also moves that store earlier and shifts registers
 * and relocation order through the rest of the body. Mismatch class:
 * instruction scheduling and register order of address computations.
 *
 * Memory card read wrapper over RPC: checks the client is initialised,
 * polls the semaphore, fills the shared request record, writes back the
 * data cache for the destination buffer, issues the RPC and marks the card
 * status as a read on success (otherwise it signals the semaphore).
 *
 * Reopen with the stores to the request record and the global destination
 * pointer reordered, or with the buffer addresses held in locals before
 * use, to see if the address materialisation order flips; the sibling write
 * function's source would show the original ordering.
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
} McReadParam;

extern MemoryCardRpcClient D_FE_002522C0;
extern McReadParam D_FE_00252340;
extern char D_FE_002527C0[];
extern char D_FE_002539C0[];
extern char D_FE_00253880[];
extern void *D_FE_002559C0;
extern int D_FE_0010A904;
extern int D_FE_0010A900;
extern char D_FE_000D15C8[];

extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifWriteBackDCache(void *, int);

int sceMcReadFast(int fd, void *buf, int count)
{
    McReadParam *request;
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904) < 0) {
        return -0xC8;
    }
    request = &D_FE_00252340;
    request->fd = fd;
    request->byte_count = count;
    request->transfer = D_FE_002527C0;
    request->dest = D_FE_002539C0;
    D_FE_002559C0 = buf;
    sceSifWriteBackDCache(D_FE_002539C0, 0x1000);
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0x16, 1, request, 0x30, D_FE_00253880, 4,
                               D_FE_000D15C8, 0);
    if (rpc_result == 0) {
        D_FE_0010A900 = 0x16;
    } else {
        SignalSema(D_FE_0010A904);
    }
    return rpc_result;
}
