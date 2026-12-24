/* func_0013DEE8 -- 28 bytes.
 *
 * A function of the boot executable at 0x0013DEE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the pause setting of a group. Returns 37 without a place for the
 * result, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x60];
    int paused;
} Object;

int func_0013DEE8(Object *self, int *out)
{
    if (!out) return 37;
    *out = self->paused;
    return 0;
}
