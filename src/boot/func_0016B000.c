/* func_0016B000 -- 104 bytes.
 *
 * A function of the boot executable at 0x0016B000; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the memory used by an output object to a table of totals once, and
 * marks the object as counted. Without a table the mark is cleared. Returns 0
 * or the error of func_0016B140.
 */

typedef struct Output {
    char pad_000[0x220];
    int counted;            /* 0x220 */
} Output;

extern int func_0016B140(Output *self, int *values);

int func_0016B000(Output *self, int *values)
{
    int result;

    if (values) {
        if (!self->counted) {
            result = func_0016B140(self, values);
            if (result) return result;
            self->counted = 1;
        }
    } else {
        result = func_0016B140(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}
