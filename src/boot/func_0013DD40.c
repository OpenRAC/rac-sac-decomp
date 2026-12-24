/* func_0013DD40 -- 28 bytes.
 *
 * A function of the boot executable at 0x0013DD40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the pitch of a group. Returns 37 without a place for the result,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0x54];
    float pitch;
} Object;

int func_0013DD40(Object *self, float *out)
{
    if (!out) return 37;
    *out = self->pitch;
    return 0;
}
