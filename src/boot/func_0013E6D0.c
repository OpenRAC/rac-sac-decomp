/* func_0013E6D0 -- 28 bytes.
 *
 * A function of the boot executable at 0x0013E6D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the value stored at 0x14 of a group. Returns 37 without a place for
 * the result, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x14];
    void *unk_14;
} Object;

int func_0013E6D0(Object *self, void **out)
{
    if (!out) return 37;
    *out = self->unk_14;
    return 0;
}
