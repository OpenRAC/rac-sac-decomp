/* sceCdDiskReady -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdDiskReady.c (commit 3470a58cb).
 */

/* libcdvd: waits for the drive to become ready over the S-command RPC (binds the server, retries, sends the mode and returns the reply), falling back to the old-module path when the semaphore is not available. */
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u8 pad0[0x24];
    int f24;
    u8 pad28[0x40 - 0x28];
} Type1;
extern int SCE_CD_debug;
extern volatile int _sceCd_rcmd_semid;
extern int D_FE_0010AA90;
extern int _sceCd_old_module;
extern char D_FE_0013F090[];
extern char D_FE_0013F0B0[];
extern char D_FE_0013F0C8[];
extern Type1 D_FE_00256450;
extern int D_FE_00256490;
extern int _sceCd_rcmdrdata[];
extern int scePrintf();
extern void func_FE_0D35B8(void);
extern int PollSema();
extern int SignalSema();
extern int sceSifInitRpc();
extern void sceSifWriteBackDCache();
extern int DIntr();
extern int EIntr();
extern s32 sceSifBindRpc(void *, s32, s32);
extern s32 sceSifCallRpc();
extern int sceCdDiskReady_old();

int sceCdDiskReady(int arg0)
{
    int i;
    int j;
    int r;

    if (SCE_CD_debug > 0) {
        scePrintf(D_FE_0013F0C8);
    }
    func_FE_0D35B8();
    if (_sceCd_rcmd_semid != PollSema(_sceCd_rcmd_semid)) {
        return arg0 != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    i = 0;
    if (D_FE_0010AA90 < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_FE_00256450, 0x8000059C, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_FE_0013F090);
                }
                j = 0x100000;
                while (j--) {
                }
                continue;
            }
            if (D_FE_00256450.f24 != 0) {
                D_FE_0010AA90 = 0;
                break;
            }
            if (i > 16) {
                SignalSema(_sceCd_rcmd_semid);
                return sceCdDiskReady_old(arg0);
            }
            j = 0x100000;
            while (j--) {
            }
            i++;
        }
    }
    r = DIntr();
    _sceCd_old_module = 0;
    if (r) {
        EIntr();
    }
    D_FE_00256490 = arg0;
    sceSifWriteBackDCache(&D_FE_00256490, 4);
    if (sceSifCallRpc(&D_FE_00256450, 0, 0, &D_FE_00256490, 4, _sceCd_rcmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_rcmd_semid);
        return arg0 != 8 ? 6 : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_FE_0013F0B0);
    }
    r = *(int *)((u32)_sceCd_rcmdrdata | 0x20000000);
    SignalSema(_sceCd_rcmd_semid);
    return r;
}
