/* func_00152400 -- 28 bytes.
 *
 * A function of the boot executable at 0x00152400; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the number that belongs to the object's field at 0x14 and stores
 * it through the result pointer.
 */

typedef struct Sound {
    char pad_00[0x14];
    int field_14;           /* 0x14 */
} Sound;

extern int func_00152420(int field_14, int *result);

int func_00152400(Sound *self, int *result)
{
    return func_00152420(self->field_14, result);
}
