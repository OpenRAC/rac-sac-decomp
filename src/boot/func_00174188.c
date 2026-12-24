/* func_00174188 -- 28 bytes.
 *
 * A function of the boot executable at 0x00174188; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00172770 with the same object and returns its result.
 */

struct Object;

extern int func_00172770(struct Object *object);

int func_00174188(struct Object *object)
{
    return func_00172770(object);
}
