/* func_001457A8 -- 64 bytes.
 *
 * A function of the boot executable at 0x001457A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise returns the result of func_00148A40 for the object and the
 * remaining argument followed by the constant 1.
 */

typedef struct Object Object;

extern int func_00148778(Object *handle, Object **out);
extern int func_00148A40(Object *self, int arg_1, int last);

int func_001457A8(Object *handle, int arg_1)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    return func_00148A40(object, arg_1, 1);
}
