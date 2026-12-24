/* func_00148910 -- 28 bytes.
 *
 * A function of the boot executable at 0x00148910; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the word at offset 0x10 of the object. Returns 37 without a place
 * for the result, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x10];
    void *field_10; /* 0x10 */
} Object;

int func_00148910(Object *self, void **out)
{
    if (!out) return 37;
    *out = self->field_10;
    return 0;
}
