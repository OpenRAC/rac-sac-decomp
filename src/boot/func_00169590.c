/* func_00169590 -- 72 bytes.
 *
 * A function of the boot executable at 0x00169590; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads one unsigned int through func_001682C0 and stores it as unsigned int
 * when the destination is given. Returns the result of the read.
 */

extern int func_001682C0(void *self, void *buffer, unsigned int size,
                         unsigned int count, unsigned int *read);

int func_00169590(void *self, unsigned int *out)
{
    unsigned int value;
    unsigned int read;
    int result;

    result = func_001682C0(self, &value, sizeof(value), 1, &read);
    if (out) {
        *out = value;
    }
    return result;
}
