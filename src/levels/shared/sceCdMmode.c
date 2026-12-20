/* sceCdMmode -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends a media-mode command to the CD RPC server: stores the mode in the
 * command buffer, flushes it, issues the RPC and returns the reply word, or 0
 * when the check or the RPC fails.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/sceCdMmode.c.
 */

extern int _sceCd_scmd_prechk(int);
extern void sceSifWriteBackDCache(void *, int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int SignalSema(int);
extern int _sceCd_scmd_semid;
extern int _sceCd_cd_scmd[];
extern int _sceCd_scmdsdata[];
extern int _sceCd_scmdrdata[];
extern int D_FE_0010C5E8[];
extern int D_FE_0010C5EC[];
extern int D_FE_0010C5F0[];

int sceCdMmode(int arg0) {
    int *state;
    int result;

    state = _sceCd_scmdsdata;
    if (_sceCd_scmd_prechk(0x22) == 0) {
        return 0;
    }
    *state = arg0;
    sceSifWriteBackDCache(state, 4);
    if (sceSifCallRpc(_sceCd_cd_scmd, D_FE_0010C5E8[0], 0, state, D_FE_0010C5EC[0],
                      _sceCd_scmdrdata, D_FE_0010C5F0[0], 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    result = *(int *)((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return result;
}
