/* func_00174120 -- 48 bytes.
 *
 * A function of the boot executable at 0x00174120; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Destroys an object: sets its method table to the one at D_00202E70 and, when
 * the lowest bit of the second argument is set, frees its memory with
 * func_00115858.
 */

struct Object {
    char pad_00[0x4C];
    const void *vtable;             /* 0x4C */
};

extern const char D_00202E70[];
extern void func_00115858(void *memory);

void func_00174120(struct Object *self, int flags)
{
    self->vtable = D_00202E70;
    if (flags & 1)
        func_00115858(self);
}
