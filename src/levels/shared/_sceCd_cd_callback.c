/* _sceCd_cd_callback -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_sceCd_cd_callback.c (commit 3470a58cb).
 */

/* N-command completion callback; its shape follows the RAC2 decompilation's version. */

extern volatile int sceCdCbfunc_num;
extern volatile int sceCdCbfunc_number;
extern volatile int D_FE_0010AA54;
extern volatile int D_FE_0010AA60;
extern volatile int _sceCd_ncmd_semid;
extern volatile int _sceCd_c_cb_sem;
extern void *volatile D_FE_00256200;

extern int iSignalSema(int);

void _sceCd_cd_callback(int *arg0) {
    sceCdCbfunc_num = *arg0;
    sceCdCbfunc_number = sceCdCbfunc_num;
    if (sceCdCbfunc_num == 0xB) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        return;
    }
    iSignalSema(_sceCd_ncmd_semid);
    if (D_FE_0010AA54 != 0 && D_FE_00256200 != 0) {
        iSignalSema(D_FE_0010AA60);
    } else {
        _sceCd_c_cb_sem = 0;
    }
    sceCdCbfunc_num = 0;
}
