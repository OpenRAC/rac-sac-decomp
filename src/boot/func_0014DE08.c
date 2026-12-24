/* func_0014DE08 -- 44 bytes.
 *
 * A function of the boot executable at 0x0014DE08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks the object up from its handle with func_0014E158 and returns that
 * function's result if it is not zero. Otherwise returns the result of
 * func_0014E4D0 for the object.
 */

typedef struct Object Object;

extern int func_0014E158(Object *handle, Object **object);
extern int func_0014E4D0(Object *object);

int func_0014DE08(Object *handle)
{
    Object *object;
    int result;

    result = func_0014E158(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0014E4D0(object);
}
