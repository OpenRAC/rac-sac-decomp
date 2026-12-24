/* func_00180EC0 -- 376 bytes.
 *
 * A function of the boot executable at 0x00180EC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the memory card request that writes bytes to a file. Returns -100
 * when the library is not set up and -200 when another request is running.
 * Otherwise it fills the request record and calls function 6 of the card
 * service without waiting. A failed call releases the semaphore and returns
 * -91; a started one stores 6 as the pending request and returns 0. The bytes
 * in front of the first 16-byte boundary travel inside the request record.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcWrite.c.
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
    int origin;
    char *data;
    int unk1C;
    unsigned char data2[0x400];
} McWriteParam;

extern MemoryCardRpcClient D_0028ACC0;
extern int D_001CD8E4[];
extern int D_001CD8E0;
extern McWriteParam D_0028AD40;
extern int D_0028C280[];
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern int func_00190FE0(int);
extern void func_00180868(void);

int func_00180EC0(int fd, unsigned char *buf, int size) {
    unsigned int i;
    int root_off;
    int base;
    int rpc_result;

    if (D_0028ACC0.is_initialized == 0) {
        return -0x64;
    }
    if (func_00190DB0(D_001CD8E4[0]) < 0) {
        return -0xC8;
    }
    D_0028AD40.fd = fd;
    if (size < 0x11) {
        D_0028AD40.origin = size;
        D_0028AD40.byte_count = 0;
        D_0028AD40.data = 0;
    } else {
        base = (int)buf - 0x10;
        root_off = (((int)buf - 1) & 0xFFFFFFF0) - base;
        D_0028AD40.byte_count = size - root_off;
        D_0028AD40.origin = root_off;
        D_0028AD40.data = buf + root_off;
    }
    for (i = 0; i < D_0028AD40.origin; i++) {
        D_0028AD40.data2[i] = buf[i];
    }
    func_00190FE0(0);
    rpc_result = func_00194BF8(&D_0028ACC0, 6, 1, &D_0028AD40, 0x30, D_0028C280, 4,
                               (void *)func_00180868, 0);
    if (rpc_result != 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0x5B;
    }
    D_001CD8E0 = 6;
    return 0;
}
