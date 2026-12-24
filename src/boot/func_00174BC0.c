/* func_00174BC0 -- 104 bytes.
 *
 * A function of the boot executable at 0x00174BC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the memory of the object in a table of totals with func_00174DD8, once:
 * the mark at 0x24 is set afterwards, and an object with the mark is skipped.
 * Without a table, calls func_00174DD8 without one and clears the mark. Returns
 * 0, or the error of func_00174DD8.
 */

typedef struct Object {
    char pad_00[0x24];
    int counted;        /* 0x24 */
} Object;

extern int func_00174DD8(Object *self, int *values);

int func_00174BC0(Object *self, int *values)
{
    int result;

    if (values) {
        if (!self->counted) {
            result = func_00174DD8(self, values);
            if (result) return result;
            self->counted = 1;
        }
    } else {
        result = func_00174DD8(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}
