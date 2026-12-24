/* func_0016F370 -- 192 bytes.
 *
 * A function of the boot executable at 0x0016F370; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes three float values and an integer to func_00152668 for the object
 * itself, then to the virtual function in slot 10 of each of its parts. An
 * error from the first call is returned at once; the results of the parts are
 * ignored and 0 is returned.
 */

/* A virtual table entry: adjustment of the object pointer, then the code. */
typedef struct Slot {
    short delta;
    short index;
    int (*func)(void *self, float arg1, float arg2, float arg3, int arg4);
} Slot;

typedef struct Part {
    char pad_000[0x130];
    Slot *vtable;           /* 0x130 */
} Part;

typedef struct Object {
    char pad_000[0xA4];
    int count;              /* 0x0A4 */
    Part *parts[16];        /* 0x0A8; up to the next known field */
} Object;

extern int func_00152668(Object *self, float arg1, float arg2, float arg3, int arg4);

int func_0016F370(Object *self, float arg1, float arg2, float arg3, int arg4)
{
    int result;
    int i;

    result = func_00152668(self, arg1, arg2, arg3, arg4);
    if (result) return result;
    for (i = 0; i < self->count; i++) {
        self->parts[i]->vtable[10].func((char *)self->parts[i] + self->parts[i]->vtable[10].delta,
                                        arg1, arg2, arg3, arg4);
    }
    return 0;
}
