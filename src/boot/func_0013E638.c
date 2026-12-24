/* func_0013E638 -- 28 bytes.
 *
 * A function of the boot executable at 0x0013E638; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the number stored at 0x34 of a group. Returns 37 without a place for
 * the result, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x34];
    int unk_34;
} Object;

int func_0013E638(Object *self, int *out)
{
    if (!out) return 37;
    *out = self->unk_34;
    return 0;
}
