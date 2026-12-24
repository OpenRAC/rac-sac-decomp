/* func_001484D0 -- 104 bytes.
 *
 * A function of the boot executable at 0x001484D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the memory of the object to a table once: a mark is set after the
 * first count. Without a table the mark is cleared. Returns the error of
 * func_00148CA0 or 0.
 */

typedef struct Object {
    char pad_00[0x28];
    int counted;    /* 0x28 */
} Object;

extern int func_00148CA0(Object *self, void *usage);

int func_001484D0(Object *self, void *usage)
{
    int result;

    if (usage) {
        if (!self->counted) {
            result = func_00148CA0(self, usage);
            if (result) return result;
            self->counted = 1;
        }
    } else {
        result = func_00148CA0(self, 0);
        if (result) return result;
        self->counted = 0;
    }
    return 0;
}
