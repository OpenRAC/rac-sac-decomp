/* func_00145848 -- 96 bytes.
 *
 * A function of the boot executable at 0x00145848; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise returns the result of func_00148740 for the object and the
 * remaining arguments followed by the constant 1.
 */

typedef struct Object Object;

extern int func_00148778(Object *handle, Object **out);
extern int func_00148740(Object *self, int arg_1, int arg_2, int arg_3, int last);

int func_00145848(Object *handle, int arg_1, int arg_2, int arg_3)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    return func_00148740(object, arg_1, arg_2, arg_3, 1);
}
