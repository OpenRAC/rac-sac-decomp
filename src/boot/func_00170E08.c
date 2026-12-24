/* func_00170E08 -- 28 bytes.
 *
 * A function of the boot executable at 0x00170E08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00172748 with the same object and returns its result.
 */

struct Object;

extern int func_00172748(struct Object *object);

int func_00170E08(struct Object *object)
{
    return func_00172748(object);
}
