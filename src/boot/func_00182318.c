/* func_00182318 -- 272 bytes.
 *
 * A function of the boot executable at 0x00182318; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the fast read of a file on the memory card. Returns -100 when the
 * library is not set up and -200 when another request is running. Otherwise it
 * keeps the read target for the request thread, fills the request record with the
 * receive buffer, writes that buffer back from the cache and calls function 22 of
 * the card service without waiting. A started call is stored as the pending
 * request, a failed one releases the semaphore; the result of the call is
 * returned.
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

extern MemoryCardRpcClient D_0028ACC0;
extern int D_001CD8E4[];
extern int D_001CD8E0;
extern McFastParam D_0028AD40;
extern char D_0028B1C0[];
extern int D_0028C280[];
extern unsigned char D_0028C3C0[0x1000];    /* data received from the card service */
extern unsigned char *D_0028E3C0;           /* the read target */
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern int func_001941C0(void *, int);
extern void func_00180868(void);

int func_00182318(int fd, unsigned char *buf, int count)
{
    int rpc_result;

    if (D_0028ACC0.is_initialized == 0) {
        return -0x64;
    }
    if (func_00190DB0(D_001CD8E4[0]) < 0) {
        return -0xC8;
    }
    D_0028AD40.fd = fd;
    D_0028AD40.byte_count = count;
    D_0028AD40.data = D_0028C3C0;
    D_0028AD40.transfer = D_0028B1C0;
    D_0028E3C0 = buf;
    func_001941C0(D_0028C3C0, 0x1000);
    rpc_result = func_00194BF8(&D_0028ACC0, 0x16, 1, &D_0028AD40, 0x30, D_0028C280, 4,
                               (void *)func_00180868, 0);
    if (rpc_result == 0)
        D_001CD8E0 = 0x16;
    else
        func_00190D80(D_001CD8E4[0]);
    return rpc_result;
}
