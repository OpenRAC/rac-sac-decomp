/* func_0014BF20 -- 28 bytes.
 *
 * A function of the boot executable at 0x0014BF20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the word at 0x234 of the object. Returns 37 without a result,
 * otherwise 0.
 */

typedef struct {
    char pad_000[0x234];
    int field_234; /* 0x234 */
} Group;

int func_0014BF20(Group *self, int *value)
{
    if (value == 0)
        return 37;
    *value = self->field_234;
    return 0;
}
