/* func_00181C40 -- 204 bytes.
 *
 * A function of the boot executable at 0x00181C40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the memory card request that removes the format of a card in a port
 * and slot. Returns -100 when the library is not set up and -200 when another
 * request is running. Otherwise it fills the request record and calls function
 * 17 of the card service without waiting. A failed call releases the semaphore
 * and returns -91; a started one stores 17 as the pending request and returns
 * 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcUnformat.c.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int reserved_00;
    int port;
    int slot;
} MemoryCardUnformatRequest;

extern MemoryCardRpcClient D_0028ACC0;
extern int D_001CD8E4[];
extern int D_001CD8E0;
extern MemoryCardUnformatRequest D_0028AD40;
extern int D_0028C280[];
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern void func_00180868(void);

int func_00181C40(int port, int slot) {
    int rpc_result;

    if (D_0028ACC0.is_initialized == 0) {
        return -0x64;
    }
    if (func_00190DB0(D_001CD8E4[0]) < 0) {
        return -0xC8;
    }
    D_0028AD40.port = port;
    D_0028AD40.slot = slot;
    rpc_result = func_00194BF8(&D_0028ACC0, 0x11, 1, &D_0028AD40, 0x30, D_0028C280, 4,
                               (void *)func_00180868, 0);
    if (rpc_result != 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0x5B;
    }
    D_001CD8E0 = 0x11;
    return 0;
}
