/* sceMcMkdir -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcMkdir.c (commit 3470a58cb).
 */

/* libmc sceMcMkdir:
 * opens with mode 0x40; a zero handle stores error 0xB in the mc error pole.
 */
extern int sceMcOpen(int port, int slot, const char *name, int mode);
extern int D_FE_0010A900;

int sceMcMkdir(int port, int slot, const char *name) {
    int fd = sceMcOpen(port, slot, name, 0x40);
    if (fd == 0)
        D_FE_0010A900 = 0xB;
    return fd;
}
