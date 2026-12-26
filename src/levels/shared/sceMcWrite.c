/* sceMcWrite -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcWrite.c (commit 3470a58cb).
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

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern McWriteParam D_FE_00252340;
extern int D_FE_00253880[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int FlushCache(int);
extern void func_FE_0D15C8(void);

int sceMcWrite(int fd, unsigned char *buf, int size) {
    unsigned int i;
    int root_off;
    int base;
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    D_FE_00252340.fd = fd;
    if (size < 0x11) {
        D_FE_00252340.origin = size;
        D_FE_00252340.byte_count = 0;
        D_FE_00252340.data = 0;
    } else {
        base = (int)buf - 0x10;
        root_off = (((int)buf - 1) & 0xFFFFFFF0) - base;
        D_FE_00252340.byte_count = size - root_off;
        D_FE_00252340.origin = root_off;
        D_FE_00252340.data = buf + root_off;
    }
    for (i = 0; i < D_FE_00252340.origin; i++) {
        D_FE_00252340.data2[i] = buf[i];
    }
    FlushCache(0);
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 6, 1, &D_FE_00252340, 0x30, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 6;
    return 0;
}
