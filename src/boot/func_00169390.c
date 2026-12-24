/* func_00169390 -- 72 bytes.
 *
 * A function of the boot executable at 0x00169390; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads one signed char through func_001682C0 and stores it as signed char
 * when the destination is given. Returns the result of the read.
 * The code does not show the sign of the value; signed is assumed from the place
 * of the function among its neighbours.
 */

extern int func_001682C0(void *self, void *buffer, unsigned int size,
                         unsigned int count, unsigned int *read);

int func_00169390(void *self, signed char *out)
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
