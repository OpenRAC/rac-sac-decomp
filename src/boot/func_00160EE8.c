/* func_00160EE8 -- 28 bytes.
 *
 * A function of the boot executable at 0x00160EE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the value at offset 0x04 of the object through the second argument.
 * Returns 0, or 37 without an output pointer.
 */

typedef struct Group {
    int unk_00;
    int field_04;  /* 0x04 */
} Group;

int func_00160EE8(Group *self, int *value)
{
    if (!value) return 37;
    *value = self->field_04;
    return 0;
}
