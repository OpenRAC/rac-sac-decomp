/* func_0013DC38 -- 28 bytes.
 *
 * A function of the boot executable at 0x0013DC38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the volume of a group. Returns 37 without a place for the result,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0x3C];
    float volume;
} Object;

int func_0013DC38(Object *self, float *out)
{
    if (!out) return 37;
    *out = self->volume;
    return 0;
}
