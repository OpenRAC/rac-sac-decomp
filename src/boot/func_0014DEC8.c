/* func_0014DEC8 -- 76 bytes.
 *
 * A function of the boot executable at 0x0014DEC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks the object up from its handle with func_0014E158 and returns that
 * function's result if it is not zero. Otherwise returns the result of
 * func_0014E5D8 for the object and the other arguments.
 */

typedef struct Object Object;

extern int func_0014E158(Object *handle, Object **object);
extern int func_0014E5D8(Object *object, int arg1, void **arg2);

int func_0014DEC8(Object *handle, int arg1, void **arg2)
{
    Object *object;
    int result;

    result = func_0014E158(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0014E5D8(object, arg1, arg2);
}
