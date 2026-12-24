/* func_0016AC78 -- 104 bytes.
 *
 * A function of the boot executable at 0x0016AC78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the memory used by an output object to a table of totals once, and
 * marks the object as counted. Without a table func_0016ADA0 is called with 0
 * and the mark is cleared. Returns 0 or the error of func_0016ADA0.
 */

typedef struct Output {
    char pad_00[0xF8];
    int counted;                /* 0xF8 */
} Output;

extern int func_0016ADA0(Output *self, int *values);

int func_0016AC78(Output *self, int *values)
{
    int result;

    if (values) {
        if (!self->counted) {
            result = func_0016ADA0(self, values);
            if (result) return result;
            self->counted = 1;
        }
    } else {
        result = func_0016ADA0(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}
