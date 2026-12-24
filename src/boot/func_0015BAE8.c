/* func_0015BAE8 -- 124 bytes.
 *
 * A function of the boot executable at 0x0015BAE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Installs four user file functions and marks them as in use; when one of
 * them is missing, all four are cleared. A block size that is not negative
 * is stored too. The first argument is not used. Returns 0.
 */

extern int D_001B8048;
extern int D_001B804C;
extern void *D_001B8050;
extern void *D_001B8054;
extern void *D_001B8058;
extern void *D_001B805C;

int func_0015BAE8(void *self, void *open, void *close, void *read, void *seek, int blockSize)
{
    if (!open || !close || !read || !seek) {
        D_001B8048 = 0;
        open = 0;
        close = 0;
        read = 0;
        seek = 0;
    } else {
        D_001B8048 = 1;
    }
    D_001B8050 = open;
    D_001B8054 = close;
    D_001B8058 = read;
    D_001B805C = seek;
    if (blockSize >= 0) D_001B804C = blockSize;
    return 0;
}
