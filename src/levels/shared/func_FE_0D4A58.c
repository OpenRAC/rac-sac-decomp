/* func_FE_0D4A58 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/scf_read_system_identifier_01EC5B78.c (commit 3470a58cb).
 */

/* Load the system identifier into the cached settings record on demand. */
extern signed char D_FE_0010C610[14];
extern const char D_FE_0013F108[];
extern int sceOpen(const char *path, int flags, ...);
extern int sceRead(int fd, void *buffer, int size);
extern int sceClose(int fd);

signed char *func_FE_0D4A58(void)
{
    signed char *identifier = D_FE_0010C610;
    if (identifier[0] == 0) {
        int fd = sceOpen(D_FE_0013F108, 1);
        if (fd >= 0) {
            sceRead(fd, identifier, 14);
            sceClose(fd);
        }
    }
    return D_FE_0010C610;
}
