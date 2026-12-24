/* func_001522A0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001522A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes a value and a result pointer on to the inverse conversion routine,
 * with the object's fields at 0x40 and 0x14 as the last two arguments.
 */

typedef struct Sound {
    char pad_00[0x14];
    int field_14;           /* 0x14 */
    char pad_18[0x28];
    int field_40;           /* 0x40 */
} Sound;

extern int func_001522D0(unsigned int value, unsigned int *result, int field_40, int field_14);

int func_001522A0(Sound *self, unsigned int value, unsigned int *result)
{
    return func_001522D0(value, result, self->field_40, self->field_14);
}
