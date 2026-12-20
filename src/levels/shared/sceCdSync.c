/* sceCdSync -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdSync.c (commit 3470a58cb).
 */

/* Adapted from the RAC2 decompilation's version: here the wait calls
   DelayThread(0xFA0) and sceSifCheckStatRpc. */

extern int SCE_CD_debug;
extern int _sceCd_c_cb_sem;
extern int _sceCd_cd_ncmd[];
extern char D_FE_0013EFE8[];

extern int scePrintf(char *, ...);
extern int DelayThread(int);
extern int sceSifCheckStatRpc(void *);

int sceCdSync(int arg0) {
    if (arg0 == 0) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_FE_0013EFE8);
        }
        while (_sceCd_c_cb_sem != 0 || sceSifCheckStatRpc(_sceCd_cd_ncmd) != 0) {
            DelayThread(0xFA0);
        }
        return 0;
    }
    if (_sceCd_c_cb_sem != 0 || sceSifCheckStatRpc(_sceCd_cd_ncmd) != 0) {
        return 1;
    }
    return 0;
}
