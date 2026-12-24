/* func_00181158 -- 380 bytes.
 *
 * A function of the boot executable at 0x00181158; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the memory card request that reports the type, the free space and the
 * format state of a card. Returns -100 when the library is not set up and -200
 * when another request is running. Otherwise it fills the request record and
 * calls function 1 of the card service without waiting. A failed call releases
 * the semaphore and returns -91; a started one stores 1 as the pending request
 * and returns 0. The three result pointers are kept for the end of the
 * request, and zero leaves a value out.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcGetInfo.c.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    void *unk1C;
} McInfoParam;

extern MemoryCardRpcClient D_0028ACC0;
extern int D_001CD8E4[];
extern int D_001CD8E0;
extern McInfoParam D_0028AD40;
extern char D_0028B1C0[];
extern int D_0028C280[];
extern int D_0028ACE8[];
extern int D_0028ACEC[];
extern int D_0028ACF0[];
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern int func_001941C0(void *, int);
extern void func_00181100(void *reply);

int func_00181158(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int rpc_result;

    if (D_0028ACC0.is_initialized == 0) {
        return -0x64;
    }
    if (func_00190DB0(D_001CD8E4[0]) < 0) {
        return -0xC8;
    }
    D_0028AD40.unk04 = arg0;
    D_0028AD40.unk08 = arg1;
    D_0028AD40.unk1C = D_0028B1C0;
    if (arg2 != 0) {
        D_0028AD40.unk14 = 1;
    } else {
        D_0028AD40.unk14 = 0;
    }
    if (arg3 != 0) {
        D_0028AD40.unk10 = 1;
    } else {
        D_0028AD40.unk10 = 0;
    }
    if (arg4 != 0) {
        D_0028AD40.unk0C = 1;
    } else {
        D_0028AD40.unk0C = 0;
    }
    D_0028ACE8[0] = arg2;
    D_0028ACEC[0] = arg3;
    D_0028ACF0[0] = arg4;
    func_001941C0(D_0028B1C0, 0xC0);
    rpc_result = func_00194BF8(&D_0028ACC0, 1, 1, &D_0028AD40, 0x30, D_0028C280, 4,
                               (void *)func_00181100, D_0028B1C0);
    if (rpc_result != 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0x5B;
    }
    D_001CD8E0 = 1;
    return 0;
}
