/* func_00145A18 -- 116 bytes.
 *
 * A function of the boot executable at 0x00145A18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise sets the bit with the given number in the 16-bit mask at offset
 * 0x24 if enable is not 0, clears it if it is 0, and returns 0.
 */

typedef struct {
    char pad_00[0x24];
    unsigned short mask; /* 0x24 */
} Object;

extern int func_00148778(Object *handle, Object **out);

static __inline__ int SetMaskBit(Object *self, int bit, int enable)
{
    if (enable) self->mask |= 1 << bit;
    else self->mask &= ~(1 << bit);
    return 0;
}

int func_00145A18(Object *handle, int bit, int enable)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    return SetMaskBit(object, bit, enable);
}
