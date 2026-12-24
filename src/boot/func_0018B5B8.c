/* func_0018B5B8 -- 264 bytes.
 *
 * A function of the boot executable at 0x0018B5B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Collects output bytes in a 128-byte buffer and writes them to the
 * descriptor whenever it is full. With the flush argument set to 1, writes
 * what is left instead and returns the write result. Otherwise returns the
 * number of bytes taken, or 0 when a write returns 0. The integer formatter
 * uses this copy.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ECC060.c.
 */
extern int func_00191328(int fd, const void *buffer, int size);

extern unsigned char D_0028EFC0[128];
extern int D_001CFC80;
extern unsigned char *D_001CFC84;

int func_0018B5B8(int fd, const unsigned char *source, unsigned int size, int flush)
{
    unsigned int i;
    if (flush == 1) {
        int result = func_00191328(fd, D_0028EFC0, D_001CFC80);
        D_001CFC80 = 0;
        D_001CFC84 = D_0028EFC0;
        return result;
    }

    for (i = 0; i < size; i++) {
        *D_001CFC84 = source[i];
        D_001CFC84++;
        if (++D_001CFC80 >= 128) {
            int result = func_00191328(fd, D_0028EFC0, D_001CFC80);
            D_001CFC84 = D_0028EFC0;
            D_001CFC80 = 0;
            if (result == 0)
                return 0;
        }
    }
    return i;
}
