/* sceMcGetInfo -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcGetInfo.c (commit 3470a58cb).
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

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern McInfoParam D_FE_00252340;
extern char D_FE_002527C0[];
extern int D_FE_00253880[];
extern int D_FE_002522E8[];
extern int D_FE_002522EC[];
extern int D_FE_002522F0[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifWriteBackDCache(void *, int);
extern void func_FE_0D1E60(void);

int sceMcGetInfo(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    D_FE_00252340.unk04 = arg0;
    D_FE_00252340.unk08 = arg1;
    D_FE_00252340.unk1C = D_FE_002527C0;
    if (arg2 != 0) {
        D_FE_00252340.unk14 = 1;
    } else {
        D_FE_00252340.unk14 = 0;
    }
    if (arg3 != 0) {
        D_FE_00252340.unk10 = 1;
    } else {
        D_FE_00252340.unk10 = 0;
    }
    if (arg4 != 0) {
        D_FE_00252340.unk0C = 1;
    } else {
        D_FE_00252340.unk0C = 0;
    }
    D_FE_002522E8[0] = arg2;
    D_FE_002522EC[0] = arg3;
    D_FE_002522F0[0] = arg4;
    sceSifWriteBackDCache(D_FE_002527C0, 0xC0);
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 1, 1, &D_FE_00252340, 0x30, D_FE_00253880, 4,
                               (void *)func_FE_0D1E60, D_FE_002527C0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 1;
    return 0;
}
