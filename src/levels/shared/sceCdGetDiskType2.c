/* sceCdGetDiskType2 -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdGetDiskType2.c (commit 3470a58cb).
 */

/* Asks the CD subsystem for the disc type through the system command channel. */
extern int _sceCd_scmd_prechk(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int SignalSema(int);
extern int _sceCd_scmd_semid;
extern int _sceCd_cd_scmd[];
extern int _sceCd_scmdrdata[];

int sceCdGetDiskType2(void)
{
    int result;

    if (_sceCd_scmd_prechk(1) == 0)
        return -1;
    if (sceSifCallRpc(_sceCd_cd_scmd, 3, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }
    result = *(int *)((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return result;
}
