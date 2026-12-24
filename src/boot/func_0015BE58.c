/* func_0015BE58 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015BE58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the value at offset 0x6F8 of the object through count. Returns 37
 * without a place for the result, otherwise 0.
 */

typedef struct System {
    char pad_000[0x6F8];
    int count;
} System;

int func_0015BE58(System *self, int *count)
{
    if (!count) return 37;
    *count = self->count;
    return 0;
}
