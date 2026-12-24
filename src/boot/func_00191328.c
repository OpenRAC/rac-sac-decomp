/* func_00191328 -- 124 bytes.
 *
 * A function of the boot executable at 0x00191328; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes to file 1 or 2 through the debug terminal, which is opened on first
 * use. Returns the result of func_00192280, or -1 for another file or when the
 * terminal cannot be opened.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/write.c.
 */

extern int D_001D0108;
extern int func_001924C8(void);
extern int func_00192280(const void *buf, int count);

int func_00191328(int fd, const void *buf, int count) {
    if ((unsigned int)(fd - 1) < 2) {
        if (D_001D0108 == 0) {
            if (func_001924C8() == 0)
                return -1;
            D_001D0108 = 1;
        }
        return func_00192280(buf, count);
    }
    return -1;
}
