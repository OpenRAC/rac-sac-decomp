/* func_00139478 -- 60 bytes.
 *
 * A function of the boot executable at 0x00139478; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the object of a handle with func_0015B460 and passes the other
 * argument on to func_0015BA48. Returns the error code when the handle is
 * not valid.
 */

extern int func_0015B460(void *handle, void **out);
extern int func_0015BA48(void *object, int *value);

int func_00139478(void *handle, int *value)
{
    void *object;
    int result = func_0015B460(handle, &object);
    if (result) return result;
    return func_0015BA48(object, value);
}
