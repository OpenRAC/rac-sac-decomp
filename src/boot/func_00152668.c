/* func_00152668 -- 132 bytes.
 *
 * A function of the boot executable at 0x00152668; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores four settings in the object, after limiting the second to 0..1,
 * the third to -1..1 and the integer to 0..256. Returns 0.
 */

typedef struct Sound {
    char pad_00[0x44];
    float field_44;         /* 0x44 */
    float field_48;         /* 0x48 */
    float field_4C;         /* 0x4C */
    int field_50;           /* 0x50 */
} Sound;

int func_00152668(Sound *self, float first, float second, float third, int number)
{
    if (second > 1.0f) {
        second = 1.0f;
    }
    if (second < 0.0f) {
        second = 0.0f;
    }
    if (third < -1.0f) {
        third = -1.0f;
    }
    if (third > 1.0f) {
        third = 1.0f;
    }
    if (number < 0) {
        number = 0;
    }
    if (number > 256) {
        number = 256;
    }
    self->field_48 = first;
    self->field_44 = second;
    self->field_4C = third;
    self->field_50 = number;
    return 0;
}
