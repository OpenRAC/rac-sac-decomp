/* sceCdSyncS -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdSyncS.c (commit 3470a58cb).
 */

/* sceCdSyncS - wait for the CD command RPC, or report its state. */

extern int sceSifCheckStatRpc(void *cd);
extern int scePrintf(const char *fmt);
extern int DelayThread(int usec);
extern int SCE_CD_debug;
extern char _sceCd_cd_scmd[];
extern char D_FE_0013EFF8[];

int sceCdSyncS(int mode) {
    if (mode == 0) {
        if (SCE_CD_debug > 0) scePrintf(D_FE_0013EFF8);
        while (sceSifCheckStatRpc(_sceCd_cd_scmd) != 0)
            DelayThread(4000);
        return 0;
    }
    return sceSifCheckStatRpc(_sceCd_cd_scmd);
}
