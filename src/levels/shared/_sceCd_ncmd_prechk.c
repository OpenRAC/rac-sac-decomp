/* _sceCd_ncmd_prechk -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_sceCd_ncmd_prechk.c (commit 3470a58cb).
 */

/* _sceCd_ncmd_prechk.
 *
 * The N-command (non-blocking) pre-check shared by the libcdvd routines: take
 * the command semaphore, remember the caller's socket, wait for the drive to
 * go idle, make sure the SIF RPC is up and the ncmd server bound, then leave
 * the semaphore held so the caller's RPC can run.
 *
 * Derived from the RAC1 decompilation (src/sdk/storage/cd_check_ncmd.c), which
 * is the same Sony libcdvd source under the same 2.9-ee compiler.  RAC5 drops
 * the ReferThreadStatus() bookkeeping that RAC1 keeps after the socket store,
 * and the retry spin is 0x100000 iterations, not 0x10000.
 *
 * The two identical back-off loops are the two `for` loops of the source; the
 * compiler emits them separately, which is what the retail stream shows. */

struct CdlCB {
    int pad_0[9];
    int unk24;                     /* +0x24: bound flag */
};

extern volatile int _sceCd_ncmd_semid;
extern int SCE_CD_debug;
extern int D_FE_0010AA5C;
extern int D_FE_0010AA7C;         /* negative = needs bind */
extern struct CdlCB _sceCd_cd_ncmd;
extern char D_FE_0013EFA8[];
extern char D_FE_0013EFD0[];

extern void func_FE_0D35B8(void);
extern int PollSema(int);
extern int SignalSema(int);
extern int scePrintf(const char *, ...);
extern int sceCdSync(int);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(void *, unsigned int, int);

int _sceCd_ncmd_prechk(int arg0) {
    int spin;

    func_FE_0D35B8();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_FE_0013EFA8, arg0, D_FE_0010AA5C);
        }
        return 0;
    }
    D_FE_0010AA5C = arg0;
    if (sceCdSync(1) != 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_FE_0010AA7C >= 0) {
        return 1;
    }
    for (;;) {
        if (sceSifBindRpc(&_sceCd_cd_ncmd, 0x80000595, 0) < 0) {
            if (SCE_CD_debug > 0) {
                scePrintf(D_FE_0013EFD0);
            }
            for (spin = 0x100000; spin != -1; spin--) {
            }
            continue;
        }
        if (_sceCd_cd_ncmd.unk24 != 0) {
            break;
        }
        for (spin = 0x100000; spin != -1; spin--) {
        }
    }
    D_FE_0010AA7C = 0;
    return 1;
}
