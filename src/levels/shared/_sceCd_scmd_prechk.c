/* _sceCd_scmd_prechk -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The S-command (blocking) pre-check of libcdvd: take the command semaphore,
 * remember the caller's id, wait for the drive to go idle, make sure SIF RPC
 * is up and the scmd server bound, then leave the semaphore held.
 */
/* Provenance: _sceCd_ncmd_prechk -- the N-command pre-check shared by the
 * libcdvd routines, derived from the RAC1 decompilation of the same Sony
 * libcdvd source; the two back-off loops are the two `for` loops of the source.
 * Adapted from rac5-sm-decomp src/boot/_sceCd_ncmd_prechk.c.
 */

struct CdlCB {
    int pad_0[9];
    int unk24;                     /* +0x24: bound flag */
};

extern volatile int _sceCd_scmd_semid;
extern int SCE_CD_debug;
extern int D_FE_0010AA58;          /* caller id of the current command */
extern int D_FE_0010AA94;          /* negative = needs bind */
extern struct CdlCB _sceCd_cd_scmd;
extern char D_FE_0013F008[];
extern char D_FE_0013F030[];

extern void func_FE_0D35B8(void);
extern int PollSema(int);
extern int SignalSema(int);
extern int scePrintf(const char *, ...);
extern int sceCdSyncS(int);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(void *, unsigned int, int);

int _sceCd_scmd_prechk(int arg0) {
    int spin;

    func_FE_0D35B8();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_FE_0013F008, arg0, D_FE_0010AA58);
        }
        return 0;
    }
    D_FE_0010AA58 = arg0;
    if (sceCdSyncS(1) != 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_FE_0010AA94 >= 0) {
        return 1;
    }
    for (;;) {
        if (sceSifBindRpc(&_sceCd_cd_scmd, 0x80000593, 0) < 0) {
            if (SCE_CD_debug > 0) {
                scePrintf(D_FE_0013F030);
            }
            for (spin = 0x100000; spin != -1; spin--) {
            }
            continue;
        }
        if (_sceCd_cd_scmd.unk24 != 0) {
            break;
        }
        for (spin = 0x100000; spin != -1; spin--) {
        }
    }
    D_FE_0010AA94 = 0;
    return 1;
}
