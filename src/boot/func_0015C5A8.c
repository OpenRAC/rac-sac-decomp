/* func_0015C5A8 -- 44 bytes.
 *
 * A function of the boot executable at 0x0015C5A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the pointer at offset 0x8C0 of the object through result. Returns
 * 0, 78 if that pointer is null or 37 without a place for the result.
 */

typedef struct System {
    char pad_000[0x8C0];
    void *field_8C0;
} System;

int func_0015C5A8(System *self, void **result)
{
    if (!result) return 37;
    if (!self->field_8C0) {
        *result = 0;
        return 78;
    }
    *result = self->field_8C0;
    return 0;
}
