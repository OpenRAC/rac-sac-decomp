/* func_001693D8 -- 80 bytes.
 *
 * A function of the boot executable at 0x001693D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads one signed char through func_001682C0 and stores it as short
 * when the destination is given. Returns the result of the read.
 */

extern int func_001682C0(void *self, void *buffer, unsigned int size,
                         unsigned int count, unsigned int *read);

int func_001693D8(void *self, short *out)
{
    signed char value;
    unsigned int read;
    int result;

    result = func_001682C0(self, &value, sizeof(value), 1, &read);
    if (out) {
        *out = value;
    }
    return result;
}
