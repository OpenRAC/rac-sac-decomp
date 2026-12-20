/* Write__10ApePs2FilePvUiP16ApeFileCompleted -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a buffer to the PS2 file descriptor and advances the file position
 * by the number of bytes written. Does nothing and returns 0 while the global
 * disable bit is set; otherwise logs the request, and reports completion
 * through the optional flag.
 */

typedef struct ApePs2File {
    char pad_000[0x100];        /* 0x000 */
    int pos_100;                /* 0x100 */
    char pad_104[0x14];         /* 0x104 */
    int fd_118;                 /* 0x118 */
} ApePs2File;

extern unsigned long long D_FE_00226958;
extern char D_FE_00132578[];
extern void Make__9ApeStringPCce(const char *fmt, ...);
extern int sceWrite(int fd, void *buf, int nbytes);

int Write__10ApePs2FilePvUiP16ApeFileCompleted(ApePs2File *self, void *buf, unsigned int nbytes,
                                               unsigned char *completed)
{
    int written;

    if (D_FE_00226958 & 0x100000000ULL) {
        return 0;
    }
    Make__9ApeStringPCce(D_FE_00132578, self, nbytes, buf);
    written = sceWrite(self->fd_118, buf, nbytes);
    self->pos_100 += written;
    if (completed != 0) {
        *completed = 1;
    }
    return written;
}
