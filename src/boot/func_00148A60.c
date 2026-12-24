/* func_00148A60 -- 28 bytes.
 *
 * A function of the boot executable at 0x00148A60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the word at offset 0x98 of the object. Returns 37 without a place
 * for the result, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x98];
    int field_98; /* 0x98 */
} Object;

int func_00148A60(Object *self, int *out)
{
    if (!out) return 37;
    *out = self->field_98;
    return 0;
}
