/* func_00180878 -- 188 bytes.
 *
 * A function of the boot executable at 0x00180878; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the memory card request of service function 20 with one parameter,
 * kept in the sixth word of the request record. Returns -100 when the library
 * is not set up and -200 when another request is running. A failed call
 * releases the semaphore and returns -91; a started one stores 20 as the
 * pending request and returns 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcFlush.c.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

extern MemoryCardRpcClient D_0028ACC0;
extern int D_001CD8E4[];
extern int D_001CD8E0;
extern int D_0028AD40[];
extern int D_0028C280[];
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern void func_00180868(void);

int func_00180878(int value) {
    int rpc_result;

    if (D_0028ACC0.is_initialized == 0) {
        return -100;
    }
    if (func_00190DB0(D_001CD8E4[0]) < 0) {
        return -200;
    }
    D_0028AD40[5] = value;
    rpc_result = func_00194BF8(&D_0028ACC0, 20, 1, D_0028AD40, 0x30, D_0028C280, 4,
                               (void *)func_00180868, 0);
    if (rpc_result != 0) {
        func_00190D80(D_001CD8E4[0]);
        return -91;
    }
    D_001CD8E0 = 20;
    return 0;
}
