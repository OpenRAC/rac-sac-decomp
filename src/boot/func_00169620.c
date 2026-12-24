/* func_00169620 -- 40 bytes.
 *
 * A function of the boot executable at 0x00169620; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the difference of the fields at 0x164 and 0x170 in the optional
 * destination, writing it once before and once after the subtraction. Returns 0,
 * or 37 without a destination.
 */

typedef struct Object {
    char pad_00[0x164];
    unsigned int position;      /* 0x164 */
    char pad_168[8];
    unsigned int start;         /* 0x170 */
} Object;

int func_00169620(Object *self, unsigned int *out)
{
    if (!out) {
        return 37;
    }
    *out = self->position;
    *out -= self->start;
    return 0;
}
