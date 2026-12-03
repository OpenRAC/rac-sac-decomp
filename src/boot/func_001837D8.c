/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/sceCdSyncS.c
 */

/* func_001837D8 - wait for the CD command RPC, or report its state. */

extern int func_00194DF8(void *cd);
extern int scePrintf(const char *fmt);
extern int func_00191DD8(int usec);
extern int SCE_CD_debug;
extern char _sceCd_cd_scmd[];
extern char sceCdSyncS_debug_fmt[];

int func_001837D8(int mode) {
    if (mode == 0) {
        if (SCE_CD_debug > 0) scePrintf(sceCdSyncS_debug_fmt);
        while (func_00194DF8(_sceCd_cd_scmd) != 0)
            func_00191DD8(4000);
        return 0;
    }
    return func_00194DF8(_sceCd_cd_scmd);
}
