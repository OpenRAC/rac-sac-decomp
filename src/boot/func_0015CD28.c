/* func_0015CD28 -- 104 bytes.
 *
 * A function of the boot executable at 0x0015CD28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0015CFF8 with the record and then marks the object, unless it
 * is already marked. Without a record the call is always made and the mark
 * is cleared. Returns 0 or the error of func_0015CFF8.
 */

typedef struct Object {
    int marked;
} Object;

extern int func_0015CFF8(Object *self, void *use);

int func_0015CD28(Object *self, void *use)
{
    int result;

    if (use) {
        if (!self->marked) {
            result = func_0015CFF8(self, use);
            if (result) return result;
            self->marked = 1;
        }
    } else {
        result = func_0015CFF8(self, 0);
        if (result) return result;
        self->marked = 0;
    }
    return 0;
}
