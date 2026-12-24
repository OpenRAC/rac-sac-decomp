/* func_0015C820 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015C820; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the address of offset 0x20 of the object through result. Returns 37
 * without a place for the result, otherwise 0.
 */

typedef struct System {
    char pad_00[0x20];
    char field_20[4];
} System;

int func_0015C820(System *self, void **result)
{
    if (!result) return 37;
    *result = self->field_20;
    return 0;
}
