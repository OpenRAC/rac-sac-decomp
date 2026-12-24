/* func_00160F08 -- 28 bytes.
 *
 * A function of the boot executable at 0x00160F08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the value at offset 0x08 of the object through the second argument.
 * Returns 0, or 37 without an output pointer.
 */

typedef struct Group {
    char pad_00[8];
    int field_08;  /* 0x08 */
} Group;

int func_00160F08(Group *self, int *value)
{
    if (!value) return 37;
    *value = self->field_08;
    return 0;
}
