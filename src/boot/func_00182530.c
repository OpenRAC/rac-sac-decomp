/* func_00182530 -- 112 bytes.
 *
 * A function of the boot executable at 0x00182530; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the 14-byte version text of the console's ROM. The first call reads
 * it from the file rom0:ROMVER into a static buffer, and later calls return
 * the buffer.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/scf_read_system_identifier_01EC5B78.c.
 */

extern signed char D_001CDA08[14];
extern const char D_002044F8[];
extern int func_00196038(const char *path, int flags, ...);
extern int func_00196680(int fd, void *buffer, int size);
extern int func_001962C8(int fd);

signed char *func_00182530(void)
{
    signed char *identifier = D_001CDA08;
    if (identifier[0] == 0) {
        int fd = func_00196038(D_002044F8, 1);
        if (fd >= 0) {
            func_00196680(fd, identifier, 14);
            func_001962C8(fd);
        }
    }
    return D_001CDA08;
}
