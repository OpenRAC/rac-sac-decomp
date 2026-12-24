/* func_0013E588 -- 28 bytes.
 *
 * A function of the boot executable at 0x0013E588; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the parent of a group. Returns 37 without a place for the result,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0x20];
    void *parent;
} Object;

int func_0013E588(Object *self, void **out)
{
    if (!out) return 37;
    *out = self->parent;
    return 0;
}
