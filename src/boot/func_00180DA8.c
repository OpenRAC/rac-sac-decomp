/* func_00180DA8 -- 276 bytes.
 *
 * A function of the boot executable at 0x00180DA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the memory card request that reads bytes from a file into a buffer.
 * Returns -100 when the library is not set up and -200 when another request is
 * running. Otherwise it fills the request record and calls function 5 of the
 * card service without waiting. A failed call releases the semaphore and
 * returns -91; a started one stores 5 as the pending request and returns 0.
 * The buffer and the reply are written back from the cache first.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcRead.c.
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
    void *dest;
    void *transfer;
} McReadParam;

extern MemoryCardRpcClient D_0028ACC0;
extern int D_001CD8E4[];
extern int D_001CD8E0;
extern McReadParam D_0028AD40;
extern char D_0028B1C0[];
extern int D_0028C280[];
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern int func_001941C0(void *, int);
extern void func_00180CF8(void *argument);

int func_00180DA8(int fd, void *buf, int count) {
    McReadParam *request;
    int rpc_result;

    if (D_0028ACC0.is_initialized == 0) {
        return -0x64;
    }
    if (func_00190DB0(D_001CD8E4[0]) < 0) {
        return -0xC8;
    }
    request = &D_0028AD40;
    request->fd = fd;
    request->dest = buf;
    request->byte_count = count;
    request->transfer = D_0028B1C0;
    func_001941C0(buf, count);
    func_001941C0(D_0028B1C0, 0xC0);
    rpc_result = func_00194BF8(&D_0028ACC0, 5, 1, request, 0x30, D_0028C280, 4,
                               (void *)func_00180CF8, D_0028B1C0);
    if (rpc_result != 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0x5B;
    }
    D_001CD8E0 = 5;
    return 0;
}
