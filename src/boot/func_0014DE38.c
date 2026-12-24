/* func_0014DE38 -- 76 bytes.
 *
 * A function of the boot executable at 0x0014DE38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks the object up from its handle with func_0014E158 and returns that
 * function's result if it is not zero. Otherwise returns the result of
 * func_0014E530 for the object and the other arguments.
 */

typedef struct Object Object;

extern int func_0014E158(Object *handle, Object **object);
extern int func_0014E530(Object *object, char *arg1, int arg2);

int func_0014DE38(Object *handle, char *arg1, int arg2)
{
    Object *object;
    int result;

    result = func_0014E158(handle, &object);
    if (result != 0) {
        return result;
    }
    return func_0014E530(object, arg1, arg2);
}
