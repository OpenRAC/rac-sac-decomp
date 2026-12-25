/* func_00100670 -- 88 bytes.
 *
 * A function of the boot executable at 0x00100670; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads from an open file and repeats the read until it succeeds. Returns the
 * number of bytes read.
 */

extern int func_00196680(int fd, void *buffer, int size);

int func_00100670(int fd, void *buffer, int size)
{
    int result;

    do {
        result = func_00196680(fd, buffer, size);
    } while (result < 0);
    return result;
}
