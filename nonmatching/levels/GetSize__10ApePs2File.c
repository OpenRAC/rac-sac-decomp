/* GetSize__10ApePs2File -- 100 bytes. FE.REL 0x0AD208 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x22; 3 of 25 words differ.
 * The attempt tests the cached size in the same register it later returns,
 * and on the early-return path it reuses that register without reloading.
 * Retail tests it in a different temporary and reloads the return register
 * in the branch delay slot. The seek sequence afterwards matches. Mismatch
 * class is register allocation and load reuse.
 *
 * Logs the file name through the string helper, then returns the cached
 * file size, measuring it with two seek calls (seek to end, then restore
 * the read position) when it is not yet known.
 *
 * Reopen with the early return written as its own branch that returns the
 * field (if size is nonzero, return it) followed by the measuring code,
 * which may force a separate reload of the field.
 */
struct ApePs2File {
    char pad_000[0x100];                /* 0x000 */
    unsigned int pos_100;               /* 0x100 read position */
    char pad_104[0x14];                 /* 0x104 */
    int fd_118;                         /* 0x118 PS2 file descriptor */
    int size_11C;                       /* 0x11C cached size */
};

extern char D_FE_001325D0[];
extern void Make__9ApeStringPCce(const char *fmt, ...);
extern int sceLseek(int fd, int offset, int whence);

int GetSize__10ApePs2File(struct ApePs2File *self)
{
    Make__9ApeStringPCce(D_FE_001325D0, self);
    if (self->size_11C == 0) {
        self->size_11C = sceLseek(self->fd_118, 0, 2);
        sceLseek(self->fd_118, self->pos_100, 0);
    }
    return self->size_11C;
}
