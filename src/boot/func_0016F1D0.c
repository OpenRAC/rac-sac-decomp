/* func_0016F1D0 -- 128 bytes.
 *
 * A function of the boot executable at 0x0016F1D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Changes the flag at offset 0x134 of the object to on or off. Turning it on
 * when it is already set does nothing. The virtual function in slot 1 is told
 * the new state first; when it returns an error, the flag is left alone and
 * the error is returned.
 */

/* A virtual table entry: adjustment of the object pointer, then the code. */
typedef struct Slot {
    short delta;
    short index;
    int (*func)(void *self, int enable);
} Slot;

typedef struct Object {
    char pad_000[0x130];
    Slot *vtable;           /* 0x130 */
    int enabled;            /* 0x134 */
} Object;

int func_0016F1D0(Object *self, int enable)
{
    int result;

    if (enable) {
        if (!self->enabled) {
            result = self->vtable[1].func((char *)self + self->vtable[1].delta, enable);
            if (result) return result;
            self->enabled = 1;
        }
    } else {
        result = self->vtable[1].func((char *)self + self->vtable[1].delta, 0);
        if (result) return result;
        self->enabled = 0;
    }
    return 0;
}
