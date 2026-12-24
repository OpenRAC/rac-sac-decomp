/* func_0015C800 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015C800; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the value at offset 0x860 of the object through result. Returns 37
 * without a place for the result, otherwise 0.
 */

typedef struct System {
    char pad_000[0x860];
    int field_860;
} System;

int func_0015C800(System *self, int *result)
{
    if (!result) return 37;
    *result = self->field_860;
    return 0;
}
