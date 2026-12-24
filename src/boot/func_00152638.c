/* func_00152638 -- 28 bytes.
 *
 * A function of the boot executable at 0x00152638; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the object's field at 0xF4 through the result pointer. Returns 0,
 * or 37 when the result pointer is null.
 */

typedef struct Sound {
    char pad_00[0xF4];
    int field_F4;           /* 0xF4 */
} Sound;

int func_00152638(Sound *self, int *result)
{
    if (result == 0) {
        return 37;
    }
    *result = self->field_F4;
    return 0;
}
