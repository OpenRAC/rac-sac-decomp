/* func_00169E80 -- 112 bytes.
 *
 * A function of the boot executable at 0x00169E80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the four callbacks shared by all objects. When one of them is
 * missing, all four and the flag D_001B8048 are cleared, otherwise the flag
 * is set to 1. Returns 0.
 */

extern int D_001B8048;
extern void *D_001B8050;
extern void *D_001B8054;
extern void *D_001B8058;
extern void *D_001B805C;

int func_00169E80(void *open, void *close, void *read, void *seek)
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
    return 0;
}
