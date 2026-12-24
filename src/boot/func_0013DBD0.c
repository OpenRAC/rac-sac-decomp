/* func_0013DBD0 -- 28 bytes.
 *
 * A function of the boot executable at 0x0013DBD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the system object a group belongs to. Returns 37 without a place for
 * the result, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x10];
    void *system;
} Object;

int func_0013DBD0(Object *self, void **out)
{
    if (!out) return 37;
    *out = self->system;
    return 0;
}
