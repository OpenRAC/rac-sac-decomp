/* func_001456D8 -- 76 bytes.
 *
 * A function of the boot executable at 0x001456D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise returns the result of func_00148A00 for the object and the
 * remaining arguments.
 */

typedef struct Object Object;

extern int func_00148778(Object *handle, Object **out);
extern int func_00148A00(Object *self, int arg_1, int arg_2);

int func_001456D8(Object *handle, int arg_1, int arg_2)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    return func_00148A00(object, arg_1, arg_2);
}
