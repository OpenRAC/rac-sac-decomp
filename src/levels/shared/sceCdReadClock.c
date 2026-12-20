/* sceCdReadClock -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdReadClock.c (commit 3470a58cb).
 */

/* sceCdReadClock: lombyte sdk/library/scecdreadclock.c without the RAC1
 * debug prints.  The 8-byte copy is unaligned, hence the packed struct. */
typedef unsigned long long u64;

struct unaligned64 {
    u64 v;
} __attribute__((packed));

extern int _sceCd_scmd_prechk(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int SignalSema(int);
extern int _sceCd_scmd_semid;
extern int _sceCd_cd_scmd[];
extern int _sceCd_scmdrdata[];

int sceCdReadClock(u64 *clock) {
    unsigned int result;

    if (_sceCd_scmd_prechk(0xF) == 0) {
        return 0;
    }
    if (sceSifCallRpc(_sceCd_cd_scmd, 1, 0, 0, 0, _sceCd_scmdrdata, 0x10, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    *(struct unaligned64 *)clock =
        *(struct unaligned64 *)((unsigned int)(_sceCd_scmdrdata + 1) | 0x20000000);
    result = *(unsigned int *)((unsigned int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return result;
}
