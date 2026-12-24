/* func_0013DFC0 -- 28 bytes.
 *
 * A function of the boot executable at 0x0013DFC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the mute setting of a group. Returns 37 without a place for the
 * result, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x5C];
    int mute;
} Object;

int func_0013DFC0(Object *self, int *out)
{
    if (!out) return 37;
    *out = self->mute;
    return 0;
}
