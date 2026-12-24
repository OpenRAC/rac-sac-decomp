/* func_0014DC88 -- 60 bytes.
 *
 * A function of the boot executable at 0x0014DC88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks the object up from its handle with func_0014E158 and returns that
 * function's result if it is not zero. Otherwise returns the result of
 * func_0014E048 for the object and the other argument.
 */

typedef struct Object Object;

extern int func_0014E158(Object *handle, Object **object);
extern int func_0014E048(Object *object, unsigned int arg1);

int func_0014DC88(Object *handle, unsigned int arg1)
{
    Object *object;
    int result;

    result = func_0014E158(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0014E048(object, arg1);
}
