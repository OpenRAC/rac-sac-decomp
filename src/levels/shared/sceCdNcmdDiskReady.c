/* sceCdNcmdDiskReady -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdNcmdDiskReady.c (commit 3470a58cb).
 */

/* Adapted from the RAC2 decompilation's version: here the guard is
   _sceCd_ncmd_prechk, the RPC is sceSifCallRpc and the semaphore release is
   SignalSema. */

extern int _sceCd_cd_ncmd[];
extern int _sceCd_ncmdrdata[];
extern int _sceCd_ncmd_semid;

extern int _sceCd_ncmd_prechk(int);
extern int sceSifCallRpc(void *, unsigned int, int, void *, void *, void *, int, void *, void *);
extern int SignalSema(int);

int sceCdNcmdDiskReady(void) {
    int r;

    if (_sceCd_ncmd_prechk(2) == 0) {
        return 0;
    }
    if (sceSifCallRpc(_sceCd_cd_ncmd, 0xE, 0, 0, 0, _sceCd_ncmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    r = *(int *)((unsigned int)_sceCd_ncmdrdata | 0x20000000);
    SignalSema(_sceCd_ncmd_semid);
    return r;
}
