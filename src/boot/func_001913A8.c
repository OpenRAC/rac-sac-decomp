/* func_001913A8 -- 116 bytes.
 *
 * A function of the boot executable at 0x001913A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads from file 0 through the debug terminal, which is opened on first use.
 * Returns the result of func_001923F8, or -1 for another file or when the
 * terminal cannot be opened.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/read.c.
 */

extern int D_001D0108;
extern int func_001924C8(void);
extern int func_001923F8(void *buf, int count);

int func_001913A8(int fd, void *buf, int count) {
    if (fd == 0) {
        if (D_001D0108 == 0) {
            if (func_001924C8() == 0)
                return -1;
            D_001D0108 = 1;
        }
        return func_001923F8(buf, count);
    }
    return -1;
}
