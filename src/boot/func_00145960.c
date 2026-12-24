/* func_00145960 -- 96 bytes.
 *
 * A function of the boot executable at 0x00145960; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise sets the bit 0x4 of the flags at offset 0x104 if enable is not 0,
 * clears it if it is 0, and returns 0.
 */

typedef struct {
    char pad_000[0x104];
    unsigned int flags; /* 0x104 */
} Object;

extern int func_00148778(Object *handle, Object **out);

static __inline__ int SetFlag4(Object *self, int enable)
{
    if (enable) self->flags |= 0x4;
    else self->flags &= ~0x4;
    return 0;
}

int func_00145960(Object *handle, int enable)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    return SetFlag4(object, enable);
}
