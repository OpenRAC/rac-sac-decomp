/* func_0015C5D8 -- 44 bytes.
 *
 * A function of the boot executable at 0x0015C5D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the pointer at offset 0x92C of the object through result. Returns
 * 0, 78 if that pointer is null or 37 without a place for the result.
 */

typedef struct System {
    char pad_000[0x92C];
    void *field_92C;
} System;

int func_0015C5D8(System *self, void **result)
{
    if (!result) return 37;
    if (!self->field_92C) {
        *result = 0;
        return 78;
    }
    *result = self->field_92C;
    return 0;
}
