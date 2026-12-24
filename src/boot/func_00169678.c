/* func_00169678 -- 28 bytes.
 *
 * A function of the boot executable at 0x00169678; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the field at 0x170 in the destination. Returns 0, or 37 without a
 * destination.
 */

typedef struct Object {
    char pad_00[0x170];
    unsigned int start;         /* 0x170 */
} Object;

int func_00169678(Object *self, unsigned int *out)
{
    if (!out) {
        return 37;
    }
    *out = self->start;
    return 0;
}
